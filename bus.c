#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h> 
#include "pthread_barrier.h"

#define BUS_CAPACITY 4 
#define CAP_PER_DEP (BUS_CAPACITY / 4)
#define STUDY_MIN_TIME 5
#define STUDY_MAX_TIME 15
#define BUS_WAIT_TIME 3
#define BUS_TRAVEL_TIME 10
#define MAX_STUDENTS 200

int num_of_students;
const char* departments[] = {"Math", "Physics", "Chemistry", "CSD"};

typedef struct {
    int am;
    int department;
    int study_time;
} Student;

Student stopA_students[MAX_STUDENTS];
Student bus_students[BUS_CAPACITY];
Student university_students[MAX_STUDENTS];
Student stopB_students[MAX_STUDENTS];

int bus_loc; /*0 = stop A, 1 = stop B, 3 = traveling*/
int bus_count = 0;
int dep_count[4] = {0,0,0,0};
int stopA_count = 0;
int university_count = 0;
int stopB_count = 0;

int students_created = 0;
int finalCount = 0;

pthread_mutex_t mutex;
pthread_mutex_t mutex2;

sem_t *sem_student;
pthread_barrier_t barrier;
pthread_barrier_t barrier2;
pthread_barrier_t barrier3;
pthread_barrier_t barrier4;
pthread_cond_t std_create_cond;
pthread_cond_t board_rdy_cond;
pthread_cond_t board_all_cond;



void print_status() {
    printf("Stop A: ");
    for (int i = 0; i < stopA_count; i++) {
        printf("[%d, %s] ", stopA_students[i].am, departments[stopA_students[i].department]);
    }
    printf("\nBus: ");
    for (int i = 0; i < bus_count; i++) {
        printf("[%d, %s] ", bus_students[i].am, departments[bus_students[i].department]);
    }
    printf("\nUniversity: ");
    for (int i = 0; i < university_count; i++) {
        printf("[%d, %s] ", university_students[i].am, departments[university_students[i].department]);
    }
    printf("\nStop B: ");
    for (int i = 0; i < stopB_count; i++) {
        printf("[%d, %s] ", stopB_students[i].am, departments[stopB_students[i].department]);
    }
    printf("\n\n");
}

void* student_thread(void* arg) {

    int am = *((int*)arg);
    int department = am % 4;
    int study_time = STUDY_MIN_TIME + rand() % (STUDY_MAX_TIME - STUDY_MIN_TIME + 1);

    pthread_mutex_lock(&mutex);
    stopA_students[stopA_count++] = (Student){am, department, study_time};
    printf("Student %d (%s) created.\n", am, departments[department]);
    print_status();
    pthread_mutex_unlock(&mutex);
    
    if (stopA_count == num_of_students) {
        pthread_cond_signal(&std_create_cond);
    }
    printf("create sent\n");
    

    pthread_mutex_lock(&mutex);
    pthread_cond_wait(&board_rdy_cond, &mutex);
    pthread_mutex_unlock(&mutex);
    if (bus_loc == 0) {
        while (stopA_count > 0) {

            pthread_mutex_lock(&mutex);
            int temp = stopA_students[stopA_count - 1].department;

            if (bus_count >= BUS_CAPACITY) {
                printf("Student %d (%s) cannot board the bus because it is full. Staying at Stop A.\n", am, departments[department]);
                print_status();
                pthread_mutex_unlock(&mutex);
                break;
            }

            if (dep_count[department] >= CAP_PER_DEP) {
                printf("Student %d (%s) cannot board the bus due to department limit. Staying at Stop A.\n", am, departments[department]);
                print_status();
                pthread_mutex_unlock(&mutex);
                break;
            }

            bus_students[bus_count++] = stopA_students[--stopA_count];
            dep_count[department]++;
            printf("Student %d (%s) boarded the bus.\n", bus_students[bus_count - 1].am, departments[temp]);
            print_status();

            sem_post(sem_student);
            pthread_mutex_unlock(&mutex);
            break;
        }
    }
    
    
    /*waits for all to be boarded*/
    //pthread_barrier_wait(&barrier2);

    /*wait for bus to travel for students to get off*/
    pthread_barrier_wait(&barrier3);
    if(bus_loc == 1) {
        pthread_mutex_lock(&mutex);
        while (bus_count > 0) {
            stopB_students[stopB_count++] = bus_students[--bus_count];
            printf("Student %d (%s) got off the bus.\n", stopB_students[stopB_count - 1].am, 
                departments[stopB_students[stopB_count - 1].department]);
            print_status();
        }
        pthread_mutex_unlock(&mutex);
    }

    pthread_barrier_wait(&barrier4);
    pthread_mutex_lock(&mutex);
    while (stopB_count > 0) {
        university_students[university_count++] = stopB_students[--stopB_count];
        printf("Student %d (%s) went to Uni.\n", university_students[university_count - 1].am, 
            departments[university_students[university_count - 1].department]);
        print_status();
    }
    finalCount++;
    pthread_mutex_unlock(&mutex);


    return NULL;
}

void* bus_thread(void* arg) {  
    
    pthread_mutex_lock(&mutex);
    
    while (stopA_count < num_of_students) {
        pthread_cond_wait(&std_create_cond, &mutex);
    }
    
    printf("\nAll students created\n\n");
    pthread_cond_broadcast(&board_rdy_cond); 
    pthread_mutex_unlock(&mutex);
    
while (1) {

    pthread_mutex_lock(&mutex);
    bus_loc = 0;
    printf("\nBus is located stop A\n\n");
    pthread_cond_signal(&board_rdy_cond);
    pthread_mutex_unlock(&mutex);

    sleep(BUS_WAIT_TIME);

    // int x;
    // sem_getvalue(&sem_student, &x);
    // printf("\n%d\n\n", x);
    
    pthread_mutex_lock(&mutex);
    printf("\nBus is on the way to University...!\n");
    bus_loc = 2;
    sleep(BUS_TRAVEL_TIME);
    bus_loc = 1;
    printf("Bus arrived at University!\n\n");
    pthread_mutex_unlock(&mutex);
    pthread_barrier_wait(&barrier3);

    pthread_mutex_lock(&mutex);
    sleep(BUS_WAIT_TIME);
    printf("\nBus is on the way to Stop A...!\n");
    bus_loc = 2;
    sleep(BUS_TRAVEL_TIME);
    bus_loc = 0;
    printf("Bus arrived at Stop A!\n\n");
    pthread_mutex_unlock(&mutex);
    pthread_barrier_wait(&barrier4);

    if (finalCount == num_of_students) {
        break;
    }

}
    
    return NULL;
}

int main() {
    /*get input for number of students*/
    do {
        printf("Enter the number of students (4 < N < 200): \n");
        scanf("%d", &num_of_students);
        printf("\n");
    } while (num_of_students < 4 || num_of_students > 200);
    int student_ids[num_of_students];

    /*initializations*/
    pthread_t students[num_of_students];
    pthread_t bus;
    sem_student = sem_open("/student_sem", O_CREAT, 0644, 0);
    if (sem_student == SEM_FAILED) {
        perror("sem_open failed"); // add the others sem
        exit(EXIT_FAILURE);
    }
    pthread_mutex_init(&mutex, NULL);
    pthread_mutex_init(&mutex2, NULL);
    pthread_barrier_init(&barrier, NULL, num_of_students+1);
    pthread_barrier_init(&barrier2, NULL, num_of_students+1);
    pthread_barrier_init(&barrier3, NULL, num_of_students+1);
    pthread_barrier_init(&barrier4, NULL, num_of_students);

    pthread_cond_init(&std_create_cond, NULL);
    pthread_cond_init(&board_rdy_cond, NULL);
    pthread_cond_init(&board_all_cond, NULL);

    /*creations*/
    if (pthread_create(&bus, NULL, bus_thread, NULL) != 0) {
        printf("Error creating bus thread");
    }

    for (int i = 0; i < num_of_students; i++) {
        student_ids[i] = i + 1;
        if (pthread_create(&students[i], NULL, student_thread, &student_ids[i]) != 0) {
            printf("Error creating student thread");
        }
    }
    /*join*/
    for (int i = 0; i < num_of_students; i++) {
        if(pthread_join(students[i], NULL) != 0) {
            printf("Error joining student thread");
        }
    }
    if(pthread_join(bus, NULL) != 0) {
            printf("Error joining student thread");
    }

    /*Hakai (Destroy)*/
    sem_close(sem_student);
    sem_unlink("/bus_sem");
    pthread_mutex_destroy(&mutex);
    pthread_mutex_destroy(&mutex2);

    pthread_cond_destroy(&std_create_cond);
    pthread_cond_destroy(&board_rdy_cond);
    pthread_cond_destroy(&board_all_cond);

    pthread_barrier_destroy(&barrier);
    pthread_barrier_destroy(&barrier2);
    pthread_barrier_destroy(&barrier3);
    pthread_barrier_destroy(&barrier4);


    return 0;
}
