#include<stdio.h>
#include "view_trains.h"


void initialize_trains() {
    trains[0] = (Train){1001, "Simanta Express", "Khulna", "Chilahati", 50, 100, "9:15am", "1766 tk", "515 tk"};
    trains[1] = (Train){1002, "Rupsha Express", "Khulna", "Chilahati", 50,100, "7:15am", "1179 tk", "515 tk"};
    trains[2] = (Train){1003, "Jahanabad Express", "Khulna", "Dhaka", 50, 100,"6:00am", "1018 tk", "445 tk"};
    trains[3] = (Train){1004, "Chitra Express", "Khulna", "Dhaka", 50, 100, "9:00am", "1449 tk", "630 tk"};
    trains[4] = (Train){1005, "Sundarban Express", "Khulna", "Dhaka", 50, 100, "9:45pm", "2151 tk", "625 tk"};
    trains[5] = (Train){1006, "Sagardari Express", "Khulna", "Rajshahi", 50, 100, "4:00am", "828 tk", "360 tk"};
    trains[6] = (Train){1007, "Kapotaksha Express", "Khulna", "Rajshahi", 50, 100, "6:45am", "828 tk", "360 tk"};
}

void view_trains() {

    system("CLS");
    printf("\nAvailable Trains:\n");
    printf("%-10s %-20s %-10s %-15s %-10s %-10s %-10s %-12s %-15s\n",
           "Train No", "Train Name", "From", "Destination", "Seats(A)", "Seats(B)", "Departure", "A-class", "B-class");
    for (int i = 0; i < MAX_TRAINS; i++) {
        printf("%-10d %-20s %-10s %-15s %-10d %-10d %-10s %-12s %-15s\n",
               trains[i].train_no,
               trains[i].train_name,
               trains[i].boarding,
               trains[i].destination,
               trains[i].available_seats_A,
               trains[i].available_seats_B,
               trains[i].time,
               trains[i].purchase_feeAclass,
               trains[i].purchase_feeBclass);
    }
}
