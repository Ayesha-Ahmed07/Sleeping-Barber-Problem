#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_CUSTOMERS 6
#define MAX_NAME_LENGTH 50
#define BILLING_FILE "billing.txt"

/*Primary OS Concepts used:
    Threads & multithreading
    Semaphores
    Mutexes
    Sleep/Usleep
    File I/O

*/

typedef struct
{
    char name[MAX_NAME_LENGTH];
} QueueNode;

typedef struct
{
    QueueNode data[MAX_CUSTOMERS];
    int front, rear;
} CustomerQueue;

CustomerQueue waitingQueue; // Queue for managing customer arrivals

sem_t waiting_Room;
sem_t barber_Chair;
sem_t barber_Pillow;
sem_t seat_Belt;
pthread_mutex_t mutex;
int flag = 0;
int temp = 25;
pthread_t lucky_customer_id; // Store the lucky customer id

typedef struct
{
    char name[MAX_NAME_LENGTH];
    int choice; // 1: Haircut, 2: Shave, 3: Facial, 4: Full Service
    float price;
} CustomerInfo;

typedef struct
{
    int facewash;
    int razor;
    int shaving_cream;
    int shampoo;
    int massage_cream;
    int oil;
} ProductInventory;

// Function prototypes
void initQueue();
void enqueue(CustomerInfo info);
CustomerInfo dequeue();
void generateFile();
void readBillingInfo(CustomerInfo *customers, int numCustomers);
void billCustomer(char *name, int choice, float price, int lucky);
void *luckyCustomer(void *customer);
void *customerThread(void *customer);
void customerFeedback();
void *barber(void *val);
void closeShop(ProductInventory *inventory, const char *filename);
void Inventory(ProductInventory *inventory, const char *filename);
void OS_Concept(const char *filename);

// Initialize the queue
void initQueue()
{
    waitingQueue.front = -1;
    waitingQueue.rear = -1;
}

// Check if the queue is empty
int isQueueEmpty()
{
    return waitingQueue.front == -1;
}

// Check if the queue is full
int isQueueFull()
{
    return (waitingQueue.front == 0 && waitingQueue.rear == MAX_CUSTOMERS - 1) ||
           (waitingQueue.front == waitingQueue.rear + 1);
}

// Enqueue a customer into the queue
void enqueue(CustomerInfo info)
{
    if (isQueueFull())
    {
        printf("Queue is full. Cannot enqueue more customers.\n");
        return;
    }
    if (waitingQueue.front == -1)
        waitingQueue.front = 0;
    waitingQueue.rear = (waitingQueue.rear + 1) % MAX_CUSTOMERS;
    strcpy(waitingQueue.data[waitingQueue.rear].name, info.name);
}

// Dequeue a customer from the queue
CustomerInfo dequeue()
{
    CustomerInfo emptyCustomer;
    strcpy(emptyCustomer.name, ""); // Set name to an empty string
    if (isQueueEmpty())
    {
        printf("Queue is empty. No customers to dequeue.\n");
        return emptyCustomer;
    }
    QueueNode *node = &waitingQueue.data[waitingQueue.front];
    CustomerInfo *customer = (CustomerInfo *)node;
    if (waitingQueue.front == waitingQueue.rear)
    {
        waitingQueue.front = -1;
        waitingQueue.rear = -1;
    }
    else
    {
        waitingQueue.front = (waitingQueue.front + 1) % MAX_CUSTOMERS;
    }
    return *customer;
}

// Generate billing file with pre-stored customer names and choices
void generateFile()
{
    FILE *file = fopen(BILLING_FILE, "w");
    if (file == NULL)
    {
        perror("Error creating billing file");
        exit(EXIT_FAILURE);
    }
    char *names[] =
        {
            "Alex","Alice", "Bob", "Charlie", "David", "Eve", "Frank", "Grace", "Henry",
            "Isabella", "Jack", "Katherine", "Liam", "Mia", "Noah", "Olivia", "Peter",
            "Quinn", "Rachel", "Samuel", "Taylor", "Uma", "Victor", "Wendy", "Xavier",
            "Yvonne", "Zachary", "Abigail", "Benjamin", "Catherine", "Daniel", "Emily",
            "Fiona", "George", "Hannah", "Ian", "Julia", "Kevin", "Lily", "Michael", "Natalie",
            "Oliver", "Penelope", "Quentin", "Rose", "Samantha", "Theodore", "Ursula", "Vincent",
            "Willa", "Xander", "Yasmine", "Zane", "Ava", "Bryan", "Chloe", "Dylan", "Emma",
            "Finn", "Gabrielle", "Hayden", "Isabelle", "Jacob", "Kayla", "Luna", "Mason", "Nora",
            "Oscar", "Paige", "Quincy", "Rebecca", "Sophia", "Toby", "Violet", "William", "Yara",
            "Zara", "Andrew", "Brooke", "Connor", "Diana", "Ethan", "Faith", "Gavin", "Hailey",
            "Ivy", "Jackson", "Kylie", "Lucas", "Megan", "Nathan", "Oliver", "Peyton", "Quinn"};

    int choices[] =
        {
            // 1: Haircut, 2: Shave, 3: Facial, 4: Full Service
            1, 2, 3, 4, 1, 2, 3, 4, 1, 2,
            3, 4, 1, 2, 3, 4, 1, 2, 3, 4,
            1, 2, 3, 4, 1, 2, 3, 4, 1, 2,
            3, 4, 1, 2, 3, 4, 1, 2, 3, 4,
            1, 2, 3, 4, 1, 2, 3, 4, 1, 2,
            3, 4, 1, 2, 3, 4, 1, 2, 3, 4,
            1, 2, 3, 4, 1, 2, 3, 4, 1, 2,
            3, 4, 1, 2, 3, 4, 1, 2, 3, 4,
            1, 2, 3, 4, 1, 2, 3, 4, 1, 2,
            3, 4, 1, 2, 3, 4, 1, 2, 3, 4};

    int numCustomers = sizeof(names) / sizeof(names[0]);

    // Write customer information to file
    for (int i = 0; i < numCustomers; i++)
    {
        fprintf(file, "%s %d\n", names[i], choices[i]);
    }

    fclose(file);

    printf("File for customer generated successfully.\n\n");
}

// Read billing information from file
void readBillingInfo(CustomerInfo *customers, int numCustomers)
{
    FILE *file = fopen(BILLING_FILE, "r");
    if (file == NULL)
    {
        perror("Error opening billing file");
        exit(EXIT_FAILURE);
    }

    printf("Reading billing information from file...\n");

    for (int i = 0; i < numCustomers; i++)
    {
        if (fscanf(file, "%49s %d", customers[i].name, &customers[i].choice) != 2)
        {
            if (feof(file))
            {
                printf("End of file reached prematurely.\n");
                break;
            }
            fprintf(stderr, "Error reading billing information from file\n");
            exit(EXIT_FAILURE);
        }
        switch (customers[i].choice)
        {
        case 1:
            customers[i].price = 400;
            break;
        case 2:
            customers[i].price = 200;
            break;
        case 3:
            customers[i].price = 650;
            break;
        case 4:
            customers[i].price = 1250;
            break;
        default:
            fprintf(stderr, "Invalid choice in billing file\n");
            exit(EXIT_FAILURE);
        }
        printf("Read customer %d: %s %d\n", i + 1, customers[i].name, customers[i].choice);
    }

    fclose(file);
}

// Bill a customer based on their choice and lucky draw status
void billCustomer(char *name, int choice, float price, int lucky)
{

    printf("Customer %s's bill: Rs. %.2f\n", name, price);
}

void customerFeedback(const char *filename, const char *name)
{
    FILE *file = fopen(filename, "a");
    if (file == NULL)
    {
        perror("Error opening feedback file");
        return;
    }

    sleep(1);
    fprintf(file, "+-------------------------------------------------------+\n");
    fprintf(file, "|                  Customer Feedback                    |\n");
    fprintf(file, "+-------------------------------------------------------+\n");
    fprintf(file, "| Customer Name: %-40s|\n", name);

    srand(time(NULL));
    int feedback;

    fprintf(file, "| Q1) How was our customer service?                         |\n");
    feedback = rand() % 4 + 1;
    switch (feedback)
    {
    case 1:
        fprintf(file, "|   Excellent customer service                          |\n");
        break;
    case 2:
        fprintf(file, "|   Good communication                                  |\n");
        break;
    case 3:
        fprintf(file, "|   Should have been better                             |\n");
        break;
    case 4:
        fprintf(file, "|   Unsatisfied                                         |\n");
        break;
    }

    fprintf(file, "| Q2) How satisfied are you with the haircut?               |\n");
    switch (feedback)
    {
    case 1:
        fprintf(file, "|   Very satisfied                                      |\n");
        break;
    case 2:
        fprintf(file, "|   Moderately satisfied                                |\n");
        break;
    case 3:
        fprintf(file, "|   Slightly satisfied                                  |\n");
        break;
    case 4:
        fprintf(file, "|   Not satisfied at all                                |\n");
        break;
    }

    fprintf(file, "| Q3) Were the used accessories up-to-date according to you?|\n");
    switch (feedback)
    {
    case 1:
        fprintf(file, "|   Yes                                                |\n");
        break;
    case 2:
        fprintf(file, "|   No                                                 |\n");
        break;
    case 3:
        fprintf(file, "|   Some were up-to-date and some were not             |\n");
        break;
    case 4:
        fprintf(file, "|   Not sure                                           |\n");
        break;
    }

    fprintf(file, "| Q4) How likely are you to recommend our barbershop to others?|\n");
    switch (feedback)
    {
    case 1:
        fprintf(file, "|   Very likely                                        |\n");
        break;
    case 2:
        fprintf(file, "|   Moderately likely                                  |\n");
        break;
    case 3:
        fprintf(file, "|   Slightly likely                                    |\n");
        break;
    case 4:
        fprintf(file, "|   Not likely at all                                  |\n");
        break;
    }

    fprintf(file, "| Q5) Will you visit our barber shop again?                |\n");
    switch (feedback)
    {
    case 1:
        fprintf(file, "|   Yes                                                |\n");
        break;
    case 2:
        fprintf(file, "|   Maybe                                              |\n");
        break;
    case 3:
        fprintf(file, "|   Not sure                                           |\n");
        break;
    case 4:
        fprintf(file, "|   No                                                 |\n");
        break;
    }

    fprintf(file, "+-------------------------------------------------------+\n");

    fclose(file);
}

void *luckyCustomer(void *customer)
{
    int luckyNumber = 1 ;// Generate random number between 0 and 100
    printf("Lucky number for discount: %d\n", luckyNumber);

    while (1)
    {
        if (sem_trywait(&waiting_Room) == 0)
        {                               // Check if waiting room is available
            pthread_mutex_lock(&mutex); // Lock before adding to waiting room
            printf("------------------------------------------------------------\n");
            printf("Lucky customer arrived!\n");
            printf("------------------------------------------------------------\n");
            pthread_mutex_unlock(&mutex); // Unlock after adding to waiting room

            // Get customer's choice for haircut package
            int choice = rand() % 4 + 1; // Randomly choose a package (1, 2, 3, or 4)
            float amount = 0;
            switch (choice)
            {
            case 1:
                amount = 400;
                break;
            case 2:
                amount = 200;
                break;
            case 3:
                amount = 650;
                break;
            case 4:
                amount = 1250;
                break;
            default:
                fprintf(stderr, "Invalid choice in billing file\n");
                exit(EXIT_FAILURE);
            }

            // Call billing function with 40% discount for lucky customer
            float discountedAmount = amount - (amount * 0.4);

            sem_post(&waiting_Room);

            sem_wait(&barber_Chair);

            printf("Lucky customer woke up the barber.\n");

            sem_post(&barber_Pillow);
            //barber service lucky customer
            sleep(1);
            sem_wait(&seat_Belt);

            sem_post(&barber_Chair);   

            // Save the lucky customer id
            lucky_customer_id = pthread_self();

            printf("------------------------------------------------------------\n");
            printf("Generating bill of Lucky Customer... \n\n");

            printf("Lucky Customer's Original bill: Rs. %.2f\n", amount);

            printf("Giving 40 Percent discount. \n");

            printf("Lucky Customer's Discounted bill: Rs. %.2f\n", discountedAmount);

            printf("------------------------------------------------------------\n");

            printf("Lucky Customer's paid the Bill \n Thankyou!");

            printf("Lucky customer's Leaving the barbershop.\n\n");

            break; // Exit loop after serving lucky customer
        }
    }

    return NULL;
}

// Customer thread
void *customerThread(void *customer)
{
    CustomerInfo *info = (CustomerInfo *)customer;

    printf("Customer %s arrived at the barbershop.\n", info->name);
    usleep(500000); // Introduce a delay to simulate customer arrival

    sem_wait(&waiting_Room);

    pthread_mutex_lock(&mutex); // Lock before adding to waiting room

    printf("\nCustomer %s entered the waiting room.\n\n", info->name);
    enqueue(*info); // Enqueue customer into the queue

    pthread_mutex_unlock(&mutex); // Unlock after adding to waiting room

    sem_wait(&barber_Chair);

    sem_post(&waiting_Room);

    printf("Customer %s woke up the barber.\n", info->name);
    sem_post(&barber_Pillow);
    sleep(1);

    // Simulate service (haircut, shave, facial, or full service)
    printf("Barber is providing service to %s...\n", info->name);
    sleep(2); // Simulate service time
    printf("Barber finished providing service to %s.\n", info->name);

    sem_wait(&seat_Belt);

    sem_post(&barber_Chair);

    // bill generation

    printf("------------------------------------------------------------\n");

    billCustomer(info->name, info->choice, info->price, pthread_equal(pthread_self(), lucky_customer_id));

    printf("------------------------------------------------------------\n");

    // Payment process
    printf("%s paid the bill.\n", info->name);

    sleep(1);

    pthread_mutex_lock(&mutex); // Lock before removing from waiting room

    customerFeedback("feedbackFile.txt", info->name);

    CustomerInfo servedCustomer = dequeue(); // Remove customer from the queue

    printf("%s's service completed. Leaving the barbershop.\n", info->name);

    pthread_mutex_unlock(&mutex); // Unlock after removing from waiting room

    return NULL;
}

// Barber thread
void *barber(void *val)
{
    while (!flag)
    {
        printf("Barber is sleeping in the chair.\n");
        sem_wait(&barber_Pillow);
        if (!flag)
        {
            printf("Barber is providing service.\n");
            usleep(1000000); // Introduce a delay to simulate service
            printf("Barber finished the service. The customer can leave now.\n");
            temp--;
            sem_post(&seat_Belt);
        }
        else
        {
            printf("Barber is going back home.\n");
        }
    }
    return NULL;
}

// Close shop function
void closeShop(ProductInventory *inventory, const char *filename)
{
    FILE *file = fopen(filename, "a");
    if (file == NULL)
    {
        perror("Error opening file");
        return;
    }
    printf("\t\t\n Shop Closing Time \n\n");
    sleep(2);

    printf("Checking stock availability...\n");
    if (inventory->facewash < 10)
    {
        printf("Stock of facewash is low.\n");
        printf("Ordering 20 facewashes.\n");
        inventory->facewash += 20;
    }
    if (inventory->razor < 10)
    {
        printf("Stock of razor is low.\n");
        printf("Ordering 20 razor.\n");
        inventory->razor += 20;
    }
    if (inventory->shaving_cream < 10)
    {
        printf("Stock of Shaving Cream is low.\n");
        printf("Ordering 20 Shaving Creams.\n");
        inventory->shaving_cream += 20;
    }
    if (inventory->shampoo < 10)
    {
        printf("Stock of Shampoo is low.\n");
        printf("Ordering 20 Shampoo.\n");
        inventory->shampoo += 20;
    }
    if (inventory->massage_cream < 10)
    {
        printf("Stock of Massage Cream is low.\n");
        printf("Ordering 20 Massage Creams.\n");
        inventory->massage_cream += 20;
    }
    if (inventory->oil < 10)
    {
        printf("Stock of Oil is low.\n");
        printf("Ordering 20 Oil.\n");
        inventory->oil += 20;
    }

    fprintf(file, "+-----------------------------------+\n");
    fprintf(file, "| Facewash:         %3d             |\n", inventory->facewash);
    fprintf(file, "| Razor:            %3d             |\n", inventory->razor);
    fprintf(file, "| Shaving Cream:    %3d             |\n", inventory->shaving_cream);
    fprintf(file, "| Shampoo:          %3d             |\n", inventory->shampoo);
    fprintf(file, "| Massage Cream:    %3d             |\n", inventory->massage_cream);
    fprintf(file, "| Oil:              %3d             |\n", inventory->oil);
    fprintf(file, "+-----------------------------------+\n");

    fclose(file);
}

void OS_Concept(const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        perror("Error opening file");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file))
    {
        printf("%s", line);
        usleep(200000); // Adjust sleep time as needed
    }

    fclose(file);
}

void Inventory(ProductInventory *inventory, const char *filename)
{
    FILE *file = fopen(filename, "a");
    if (file == NULL)
    {
        perror("Error opening file");
        return;
    }

    // Seed random number generator
    srand(time(NULL));

    // Initialize inventory with random values
    inventory->facewash = rand() % 50 + 1;
    inventory->razor = rand() % 50 + 1;
    inventory->shaving_cream = rand() % 50 + 1;
    inventory->shampoo = rand() % 50 + 1;
    inventory->massage_cream = rand() % 50 + 1;
    inventory->oil = rand() % 50 + 1;

    fprintf(file, "+----------------------------------+\n");
    fprintf(file, "| Facewash:         %d             |\n", inventory->facewash);
    fprintf(file, "| Razor:            %d             |\n", inventory->razor);
    fprintf(file, "| Shaving Cream:    %d             |\n", inventory->shaving_cream);
    fprintf(file, "| Shampoo:          %d             |\n", inventory->shampoo);
    fprintf(file, "| Massage Cream:    %d             |\n", inventory->massage_cream);
    fprintf(file, "| Oil:              %d             |\n", inventory->oil);
    fprintf(file, "+----------------------------------+\n");

    fclose(file);
}

int main()
{
    srand(time(NULL)); // Seed random number generator

    printf("Welcome to the barbershop!\n\n");

    printf("Let's dive in and discover the exciting world of OS concepts!\n\n");

    usleep(2000000);

    generateFile();

    OS_Concept("Os_concept.txt"); // Print explanation of OS concepts

    sem_init(&waiting_Room, 0, 6);
    sem_init(&barber_Chair, 0, 1);
    sem_init(&barber_Pillow, 0, 0);
    sem_init(&seat_Belt, 0, 0);

    pthread_mutex_init(&mutex, NULL);
    flag = 0;
    temp = 25;

    // Initialize the inventory with random values
    ProductInventory inventory;

    Inventory(&inventory, "inventory.txt"); // Write initial inventory to file

    sleep(1);
    // Initialize the queue
    initQueue();

    pthread_t barber_id;
    pthread_t lucky_customer_id;
    pthread_t customer_id[MAX_CUSTOMERS];

    // Create barber thread
    if (pthread_create(&barber_id, NULL, barber, NULL) != 0)
    {
        fprintf(stderr, "Error creating barber thread\n");
        exit(EXIT_FAILURE);
    }
    if (pthread_create(&lucky_customer_id, NULL, luckyCustomer, NULL) != 0)
    {
        fprintf(stderr, "Error creating Lucky Customer thread\n");
        exit(EXIT_FAILURE);
    }

    printf("Barber thread created successfully. \n");

    printf("Creating a separate thread for the barber allows the barbershop to handle multiple customers concurrently.\n\n");

    sleep(3);

    // Read customer information from billing file
    CustomerInfo customers[MAX_CUSTOMERS];
    int numCustomers = 0;

    printf("\n");
    readBillingInfo(customers, MAX_CUSTOMERS);
    printf("\n");

    // Create customer threads
    for (int i = 0; i < MAX_CUSTOMERS && customers[i].name[0] != '\0'; i++)
    {
        if (pthread_create(&customer_id[i], NULL, customerThread, &customers[i]) != 0)
        {
            fprintf(stderr, "Error creating Customer thread\n");
            exit(EXIT_FAILURE);
        }
        numCustomers++;
        usleep(500000); // Introduce a delay between customer arrivals
    }

    // Wait for all customers to complete
    for (int i = 0; i < numCustomers; i++)
    {
        pthread_join(customer_id[i], NULL);
    }

    // Set flag to signal barber to go home
    flag = 1;
    sem_post(&barber_Pillow);

    pthread_join(barber_id, NULL);
    pthread_join(lucky_customer_id, NULL);

    //   Close the shop and reorder products if necessary
    closeShop(&inventory, "inventory.txt");

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}
