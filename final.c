#include<stdio.h>
#include<string.h>

void showMovies(char movie[][40]);
void showDetails(int m, char movie[][40], char info[][250], int price[]);
void showSeats(char row[][20], int seat[][4][4], int m, int t);
void showTimes(char time[][10]);
void makeBill(int basePrice, int r, int *bill);

int main() {
    char movie[4][40]= {
        "Black Adam",
        "SpiderMan No Way Home",
        "Black Panther: Wakanda Forever",
        "Avatar: The Way Of Water"
    };
    char info[4][250]= {
        "In ancient Kahndaq, Teth Adam was bestowed the almighty powers of the gods.",
        "Peter Parker asks Doctor Strange for help after his secret identity is revealed.",
        "The people of Wakanda fight to protect their home after King T'Challa's death.",
        "Jake Sully and Neytiri work together to protect their family on Pandora."
    };
    int price[4]= {25, 22, 24, 28};
    char row[4][20]= {
        "Front Row",
        "Back Row",
        "Side Row",
        "Middle Row"
    };
    char time[4][10]= {
        "9:00",
        "11:00",
        "14:00",
        "17:00"
    };
   int seat[4][4][4]= {0};
   int menu, m, r, t, bill= 0;
   char name[30];

   while(1) {
        printf("\n----------------Welcome To Booking Of Movies----------------\n");
        printf("1. Book a Ticket\n");
        printf("2. Cancel a Booking\n");
        printf("3. Exit\n");
        printf("------------------------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &menu);

        if (menu==1) {
            printf("\n--- Select Movie ---\n");
            showMovies(movie);
            printf("Enter the number for movie: ");
            scanf("%d", &m);

            if(m<1 || m>4) {
                printf("Wrong movie number!\n");
                continue;
            }
            m = m-1;
            printf("------------------------------------------------------------\n");
            showDetails(m, movie, info, price);
            printf("------------------------------------------------------------\n");

            showTimes(time);
            printf("Enter number for timing: ");
            scanf("%d", &t);
            if (t<1 || t>4) {
                printf("Wrong timing number!\n");
                continue;
            }
            t= t-1;
            printf("------------------------------------------------------------\n");

            showSeats(row, seat, m, t);
            printf("Enter number for seat: ");
            scanf("%d", &r);

            if(r<1 || r>4) {
                printf("Wrong seat number!\n");
                continue;
            }
            r= r-1;
            if(seat[m][t][r]==1) {
                printf("\n[!] Sorry! %s is already BOOKED for %s at %s.\n", row[r], movie[m], time[t]);
                continue;
            }
            printf("------------------------------------------------------------\n");
            printf("Enter your name: ");
            scanf("%s", name);

            makeBill(price[m], r, &bill);
            seat[m][t][r] = 1;
            printf("\n==================== MOVIE TICKET BILL ====================\n");
            printf("Customer Name : %s\n", name);
            printf("Movie Name    : %s\n", movie[m]);
            printf("Show Timing   : %s\n", time[t]);
            printf("Seat Row      : %s\n", row[r]);
            printf("Total Bill    : %d$\n", bill);
            printf("Status        : BOOKED\n");
            printf("===========================================================\n");

        }
        else if(menu==2) {
            printf("\n---------------- Cancel Movie Booking ----------------\n");
            showMovies(movie);
            printf("Select movie number to cancel: ");
            scanf("%d", &m);

            showTimes(time);
            printf("Select timing number: ");
            scanf("%d", &t);

            showSeats(row, seat, m - 1, t - 1);
            printf("Select seat row number to cancel: ");
            scanf("%d", &r);

            if(m>=1 && m<=4 && t>=1 && t<=4 && r>=1 && r<=4) {
                if(seat[m-1][t-1][r-1] == 1){
                    seat[m-1][t-1][r-1] = 0;
                    printf("\n[Success] Booking cancelled! %s is now AVAILABLE again.\n", row[r - 1]);
                }
                else {
                   printf("\n[!] This seat is not booked yet, so cannot cancel.\n");
                }
            }
            else {
                printf("\n[!] Invalid selection!\n");
            }
        }
        else if (menu==3) {
            printf("\nThank you! Program closed.\n");
            break;
        } else {
            printf("\nInvalid choice! Please enter 1, 2, or 3.\n");
        }
   }
   return 0;
}


void showMovies(char movie[][40]) {
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, movie[i]);
    }
}


void showDetails(int m, char movie[][40], char info[][250], int price[]) {
    printf("Movie name: %s\n", movie[m]);
    printf("Description: %s\n", info[m]);
    printf("Base Price: %d$\n", price[m]);
}


void showTimes(char time[][10]) {
    for (int i = 0; i < 4; i++) {
        printf("[%d] %s\n", i + 1, time[i]);
    }
}


void showSeats(char row[][20], int seat[][4][4], int m, int t) {
    printf("Live Seat Availability:\n");
    for (int i = 0; i < 4; i++) {
        if (seat[m][t][i] == 0) {
            printf("%d. %-12s -> [Available]\n", i + 1, row[i]);
        } else {
            printf("%d. %-12s -> [Booked]\n", i + 1, row[i]);
        }
    }
}


void makeBill(int basePrice, int r, int *bill) {
    char isStudent[10];


    if (r == 3) {
        *bill = basePrice + 6;
        printf("Note: Middle Row VIP charge (+6$) added.\n");
    } else if (r == 1) {
        *bill = basePrice + 3;
        printf("Note: Back Row charge (+3$) added.\n");
    } else {
        *bill = basePrice;
    }

    
    printf("Are you a student? Type 'yes' for 4$ discount (or 'no'): ");
    scanf("%s", isStudent);

    if (strcmp(isStudent, "yes") == 0 || strcmp(isStudent, "YES") == 0) {
        *bill = *bill - 4;
        printf("Student discount (-4$) applied!\n");
    }
}
