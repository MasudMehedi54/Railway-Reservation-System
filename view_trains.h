#ifndef VIEW_TRAINS_H
#define VIEW_TRAINS_H

#define MAX_TRAINS 7

// Structure to store train details
typedef struct {
    int train_no;
    char train_name[50];
    char boarding[30];
    char destination[30];
    int available_seats_A;
    int available_seats_B;
    char time[30];
    char purchase_feeAclass[10];
    char purchase_feeBclass[10];
} Train;


//global variable
extern Train trains[MAX_TRAINS];


//function declaration
void initialize_trains();
void view_trains();

#endif // VIEW_TRAINS_H

