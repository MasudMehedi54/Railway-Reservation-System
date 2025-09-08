#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "view_trains.h"
#include"signup_login.h"

//macro defining(global variables)

#define MAX_TICKETS 1050
#define MAX_TICKETS_PER_USER 2

char cl;

// Structure to store ticket details
typedef struct {
    int ticket_id;
    int train_no;
    char passenger_name[50];
    int passenger_age;
    char phone[12];
    char seat_class;
} Ticket;

// Global variables
Train trains[MAX_TRAINS];
Ticket tickets[MAX_TICKETS];
int ticket_count = 0;

// Function declarations
void load_tickets_from_file();
void save_tickets_to_file();
void save_seats_to_file();
void load_seats_from_file();

void reserve_ticket();
void cancel_ticket();
void view_reserved_tickets();

int main() {
    system("color 03");
    int choice1,choice;


    // Front tab
    printf("\t\t====================*=*=*=*=======================\n");
    printf("\t\t|                                                |\n");
    printf("\t\t|        -----------------------------           |\n");
    printf("\t\t|         RAILWAY RESERVATION  SYSTEM            |\n");
    printf("\t\t|        -----------------------------           |\n");
    printf("\t\t|                                                |\n");
    printf("\t\t|                                                |\n");
    printf("\t\t|                                                |\n");
    printf("\t\t|              BROUGHT TO YOU BY                 |\n");
    printf("\t\t|       <->   ROHAN && FUAD && OMI  <->          |\n");
    printf("\t\t|                                                |\n");
    printf("\t\t=====================*=*=*=*======================\n\n\n");

    initialize_trains();
    load_seats_from_file();  // Load seats before anything else
    load_tickets_from_file();


        // infinite loop
        while (1) {
        printf("Welcome to Railway Management system:\n");
        printf("1. Signup\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice1);
        getchar(); // Consume newline character

        switch (choice1) {
            case 1:
                signup();
                break;
            case 2:
               if(login()){

            while(1){
        printf("\n1. View Train Details\n");
        printf("2. Reserve Ticket\n");
        printf("3. View Reserved Tickets\n");
        printf("4. Cancel Ticket\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');  // Clear the input buffer
            continue;
        }

        if (choice < 1 || choice > 5) {
            printf("Invalid choice!\n");
            continue;
        }

        switch (choice) {
            case 1:
                view_trains();
                break;
            case 2:
                reserve_ticket();
                break;
            case 3:
                view_reserved_tickets();
                break;
            case 4:
                cancel_ticket();
                break;
            case 5:
                save_tickets_to_file();
                save_seats_to_file();
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
   }
}
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }


  }

  getchar(); // Consume newline character


    return 0;
}



void load_tickets_from_file() {
    FILE *ptr = fopen("ticketinfo.txt", "r");
    if (ptr == NULL) return;

    while (fscanf(ptr, "%d %d %s %d %s %c\n",
                  &tickets[ticket_count].ticket_id,
                  &tickets[ticket_count].train_no,
                  tickets[ticket_count].passenger_name,
                  &tickets[ticket_count].passenger_age,
                  &tickets[ticket_count].phone,
                  &tickets[ticket_count].seat_class) != EOF) {
        ticket_count++;
    }

    fclose(ptr);
}

void save_tickets_to_file() {
    FILE *ptr = fopen("ticketinfo.txt", "w");
    if (ptr == NULL) {
        printf("Error saving tickets to file.\n");
        return;
    }

    for (int i = 0; i < ticket_count; i++) {
        fprintf(ptr, "%d %d %s %d %s %c\n",
                tickets[i].ticket_id,
                tickets[i].train_no,
                tickets[i].passenger_name,
                tickets[i].passenger_age,
                tickets[i].phone,
                tickets[i].seat_class
                );
    }

    fclose(ptr);
}


void reserve_ticket() {
    int train_no, train_index = -1;
    char passenger_name[50];
    int passenger_age;
    char phone[12];
    char cost[10];
    int num_tickets;
    //int serial=ticket_count;

    printf("\nEnter Train no: ");
    scanf("%d", &train_no);


    for (int i = 0; i < MAX_TRAINS; i++) {
        if (trains[i].train_no == train_no) {

            printf("\nYour Train:%s\n\n",trains[i].train_name);
            train_index = i;
            break;
        }
    }

    if (train_index == -1) {
        printf("Invalid train no!\n");
        return;
    }

    if (trains[train_index].available_seats_A <= 0) {
        printf("No seats available on this train.\n");
        return;
    }
    if (trains[train_index].available_seats_B <= 0) {
        printf("No seats available on this train.\n");
        return;
    }

      printf("Enter number of tickets to reserve (max %d): ", MAX_TICKETS_PER_USER);
    scanf("%d", &num_tickets);
    //trains[train_index].available_seats-=num_tickets;

    if (num_tickets < 1 || num_tickets > MAX_TICKETS_PER_USER) {
        printf("Invalid number of tickets.\n");
        return;
    }

    for(int i=0;i<num_tickets;i++){

    printf("Enter Passenger Nickname: ");
    scanf("%s", passenger_name);
    printf("Enter Passenger Age: ");
    scanf("%d", &passenger_age);
    printf("Enter Passenger Phone number: ");
    scanf("%s",phone);
    printf("Select Class (A or B): ");
    scanf(" %c", &cl);  // Added space before %c to consume the leftover newline.

     if (cl == 'A' || cl == 'a') {

    strcpy(cost, trains[train_index].purchase_feeAclass);  // Use train_index.
    printf("\nYou have to pay: %s\n", cost);
    trains[train_index].available_seats_A--;

      } else if (cl == 'B' || cl == 'b') {
    strcpy(cost, trains[train_index].purchase_feeBclass);  // Use train_index.
    printf("\nYou have to pay: %s\n", cost);
    trains[train_index].available_seats_B--;
      } else {
    printf("Invalid class selected. Reservation canceled.\n");
    return;
   }
   printf("You must exit before canceling ticket!\n ");
   save_seats_to_file();

    int new_ticket_id = get_next_ticket_id();
    //passenger info
    tickets[ticket_count] = (Ticket){new_ticket_id, train_no, "", passenger_age, "",cl};
    strcpy(tickets[ticket_count].passenger_name, passenger_name);
    strcpy(tickets[ticket_count].phone, phone);
    ticket_count++;

    save_tickets_to_file();

    printf("\nTicket reserved successfully!\nTicket ID: %d\n", tickets[ticket_count - 1].ticket_id);
  }
}

void cancel_ticket() {
    if (ticket_count == 0) {
        printf("\nNo tickets reserved yet. Nothing to cancel.\n");
        return;
    }

    int ticket_id, ticket_index = -1;

    printf("\nEnter Ticket ID to cancel: ");
    scanf("%d", &ticket_id);

    for (int i = 0; i < ticket_count; i++) {
        if (tickets[i].ticket_id == ticket_id) {
            ticket_index = i;
            break;
        }
    }

    if (ticket_index == -1) {
        printf("Invalid Ticket ID! Ticket not found.\n");
        return;
    }

    int train_no = tickets[ticket_index].train_no;
    for (int i = 0; i < MAX_TRAINS; i++) {
        if (trains[i].train_no == train_no) {

            if(tickets[ticket_index].seat_class=='A'||tickets[ticket_index].seat_class=='a')trains[i].available_seats_A++;
            if(tickets[ticket_index].seat_class=='B'|| tickets[ticket_index].seat_class=='b')trains[i].available_seats_B++;

            break;
        }
        save_seats_to_file();

    }

    for (int i = ticket_index; i < ticket_count - 1; i++) {
        tickets[i] = tickets[i + 1];
    }

    ticket_count--;
    save_tickets_to_file();
    printf("Ticket with ID %d has been canceled successfully.\n", ticket_id);
}

void view_reserved_tickets() {
    if (ticket_count == 0) {
        printf("\nNo tickets reserved yet.\n");
        return;
    }

    printf("\nReserved Tickets:\n");
    printf("%-10s %-15s %-15s %-10s %-10s\n", "Ticket ID", "Passenger Name", "Train No", "Age", "class");
    for (int i = 0; i < ticket_count; i++) {
        printf("%-10d %-15s %-15d %-10d %-10c\n",
                tickets[i].ticket_id,
                tickets[i].passenger_name,
                tickets[i].train_no,
                tickets[i].passenger_age,
                tickets[i].seat_class

                );
    }
}

void save_seats_to_file() {
    FILE *file_ptr = fopen("seats.txt", "w");
    if (file_ptr == NULL) {
        printf("Error saving seats to file.\n");
        return;
    }

    for (int i = 0; i < MAX_TRAINS; i++) {
        fprintf(file_ptr, "%d\n%d %d\n", trains[i].train_no, trains[i].available_seats_A, trains[i].available_seats_B);
    }

    fclose(file_ptr);
}

void load_seats_from_file() {
    FILE *file_ptr = fopen("seats.txt", "r");
    if (file_ptr == NULL) {
        printf("Seat file not found. Initializing default seat values.\n");
        for (int i = 0; i < MAX_TRAINS; i++) {

        }
        save_seats_to_file();  // Save these defaults for next time
        return;
    }

    for (int i = 0; i < MAX_TRAINS; i++) {
        if (fscanf(file_ptr, "%d\n%d %d\n", &trains[i].train_no,
                   &trains[i].available_seats_A, &trains[i].available_seats_B) != 3) {

        }
    }

    fclose(file_ptr);
}

//serial
int get_next_ticket_id() {
    int max_id = 0;
    for (int i = 0; i < ticket_count; i++) {
        if (tickets[i].ticket_id > max_id) {
            max_id = tickets[i].ticket_id;
        }
    }
    return max_id + 1;  // Generate new unique Ticket ID
}



