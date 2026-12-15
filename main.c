#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOVIES 5
#define ROWS 5
#define COLS 6
#define FILE_NAME "bookings.txt"

char movies[MOVIES][50] = {
    "Leo",
    "Vikram",
    "Jailer",
    "Master",
    "Beast"
};

float prices[MOVIES] = {150, 180, 160, 140, 130};

int booked[MOVIES][ROWS][COLS] = {0};

// Read integer safely
int readNumber() {
    char input[100];
    fgets(input, sizeof(input), stdin);
    return atoi(input);
}


void loadBookings() {
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL)
        return;

    int movie, row, col;
    char name[100];

    while (fscanf(fp, "%d %d %d %[^\n]\n",
                  &movie, &row, &col, name) == 4) {

        if (movie >= 0 && movie < MOVIES &&
            row >= 1 && row <= ROWS &&
            col >= 1 && col <= COLS) {

            booked[movie][row - 1][col - 1] = 1;
        }
    }

    fclose(fp);
}


void displayMovies() {
    printf("\n========== AVAILABLE MOVIES ==========\n");

    for (int i = 0; i < MOVIES; i++) {
        printf("%d. %-15s Rs. %.2f\n",
               i + 1, movies[i], prices[i]);
    }
}


void displaySeats(int movie) {
    printf("\n========== SEAT LAYOUT ==========\n");
    printf("O = Available | X = Booked\n\n");

    printf("      ");
    for (int j = 1; j <= COLS; j++)
        printf("%d ", j);

    printf("\n");

    for (int i = 0; i < ROWS; i++) {
        printf("Row %d ", i + 1);

        for (int j = 0; j < COLS; j++) {
            if (booked[movie][i][j])
                printf("X ");
            else
                printf("O ");
        }

        printf("\n");
    }
}

// Book tickets
void bookTicket() {
    int movie, row, col, quantity;
    char name[100];

    displayMovies();

    printf("\nSelect movie number: ");
    movie = readNumber() - 1;

    if (movie < 0 || movie >= MOVIES) {
        printf("Invalid movie selection!\n");
        return;
    }

    printf("Enter customer name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    if (strlen(name) == 0) {
        printf("Customer name cannot be empty!\n");
        return;
    }

    printf("Enter number of tickets: ");
    quantity = readNumber();

    if (quantity <= 0 || quantity > ROWS * COLS) {
        printf("Invalid ticket quantity!\n");
        return;
    }

    displaySeats(movie);

    FILE *fp = fopen(FILE_NAME, "a");

    if (fp == NULL) {
        printf("Unable to open booking file!\n");
        return;
    }

    int successful = 0;

    for (int i = 0; i < quantity; i++) {
        printf("\nBooking ticket %d\n", i + 1);

        printf("Enter row number (1-5): ");
        row = readNumber();

        printf("Enter seat number (1-6): ");
        col = readNumber();

        if (row < 1 || row > ROWS ||
            col < 1 || col > COLS) {
            printf("Invalid seat selection!\n");
            i--;
            continue;
        }

        if (booked[movie][row - 1][col - 1]) {
            printf("Sorry! Seat already booked.\n");
            i--;
            continue;
        }

        booked[movie][row - 1][col - 1] = 1;

        fprintf(fp, "%d %d %d %s\n",
                movie, row, col, name);

        successful++;

        printf("Seat booked successfully!\n");
    }

    fclose(fp);

    printf("\n========== BOOKING SUMMARY ==========\n");
    printf("Customer Name : %s\n", name);
    printf("Movie         : %s\n", movies[movie]);
    printf("Tickets       : %d\n", successful);
    printf("Total Amount  : Rs. %.2f\n",
           successful * prices[movie]);

    printf("Booking completed successfully!\n");
}


void viewBookings() {
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("\nNo bookings available!\n");
        return;
    }

    int movie, row, col;
    char name[100];
    int count = 0;

    printf("\n========== BOOKING DETAILS ==========\n");

    while (fscanf(fp, "%d %d %d %[^\n]\n",
                  &movie, &row, &col, name) == 4) {

        if (movie >= 0 && movie < MOVIES) {
            printf("\nCustomer : %s\n", name);
            printf("Movie    : %s\n", movies[movie]);
            printf("Seat     : Row %d, Seat %d\n", row, col);
            printf("Price    : Rs. %.2f\n", prices[movie]);
            count++;
        }
    }

    if (count == 0)
        printf("No bookings available!\n");

    fclose(fp);
}


int main() {
    int choice;

    loadBookings();

    printf("====================================\n");
    printf("   MOVIE TICKET RESERVATION SYSTEM  \n");
    printf("====================================\n");

    while (1) {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. View Movies\n");
        printf("2. Book Tickets\n");
        printf("3. View Bookings\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        choice = readNumber();

        switch (choice) {
            case 1:
                displayMovies();
                break;

            case 2:
                bookTicket();
                break;

            case 3:
                viewBookings();
                break;

            case 4:
                printf("\nThank you for using our system!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}