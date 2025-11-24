#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXTICKETS 100
#define MAX_TRIPS 100

// Structs
struct Location {
    char name[50];      
    char address[100];   
};
struct Trip {
    char tripId[20]; 
    struct Location departure; 
    struct Location destination; 
    char date[20]; 
    int totalSeats;
    int bookedSeats;
};
struct Passenger {
    char name[50];
    char phone[20]; 
};
struct Ticket {
    char ticketId[20]; 
    char tripId[20];
    struct Passenger passenger; 
    int seatNumber; 
    double price; 
    int paymentStatus; 
    char date[20]; 
};


struct Trip trips[MAX_TRIPS];
int tripCount = 0;


void clearInputBuffer();
void inputString(char *prompt, char *str, int size);
int isTripIdUnique(const char *tripId);
int isEmptyString(const char *str);
void showMenu();
void addTrip();
void updateTripInfo();
void bookTicket();

int main() {
    int choice, flag = 0;
    while(1){
        showMenu();
        printf("Moi ban nhap lua chon: ");
        char choiceBuf[32];
        if (fgets(choiceBuf, sizeof(choiceBuf), stdin) == NULL) {
            printf("Loi nhap! thu lai\n");
            clearInputBuffer();
            continue;
        }
        choice = atoi(choiceBuf);
        switch(choice){
            case 1:
                addTrip();
                flag = 1;
                break;
            case 2:
                if(flag==0){
                    printf("Moi ban nhap 1 truoc!\n");
                } else{
                    updateTripInfo();
                }
                break;
            case 3:
                if(flag==0){
                    printf("Moi ban nhap 1 truoc!\n");
                } else{
                    bookTicket();
                }
                break;
            case 9:
                printf("Tam biet!\n");
                return 0;
            default :
                printf("Loi! moi ban nhap lai\n");
        }
    }
    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


void inputString(char *prompt, char *str, int size) {
    while(1) {
        printf("%s", prompt);
        if (fgets(str, size, stdin) == NULL) {
            str[0] = '\0';
        } else {
            str[strcspn(str, "\n")] = '\0'; 
        }
        if(strlen(str) == 0) {
            printf("khong duoc bo trong.\n");
            continue;
        }
        break;
    }
}

int isTripIdUnique(const char *tripId) {
    for (int i = 0; i < tripCount; i++) {
        if (strcmp(trips[i].tripId, tripId) == 0) {
            return 0; 
        }
    }
    return 1; 
}

int isEmptyString(const char *str) {
    return (str == NULL) || (strlen(str) == 0);
}

void showMenu() {
    const char *menuLines[] = {
        "========== QUAN LY VE XE KHACH ==========",
        "| 1. Them chuyen xe moi                  |",
        "| 2. Cap nhat thong tin chuyen xe        |",
        "| 3. Dat ve                              |",
        "| 4. Kiem tra tinh trang ve              |",
        "| 5. Liet ke chuyen xe                   |",
        "| 6. Thanh toan ve                       |",
        "| 7. Quan ly trang thai ve               |",
        "| 8. bao cao doanh thu va thong ke ve    |",
        "| 9. Thoat                               |",
        "=========================================="
    };
    int n = sizeof(menuLines) / sizeof(menuLines[0]);
    for (int i = 0; i < n; i++) {
        printf("%s\n", menuLines[i]);
    }
}

void addTrip() {
    if(tripCount >= MAX_TRIPS) {
        printf("Danh sach chuyen xe da day.\n");
        return;
    }

    struct Trip newTrip;
    char temp[100];

    while(1) {
        inputString("Nhap ma chuyen xe: ", temp, sizeof(temp));
        if(!isTripIdUnique(temp)) {
            printf("Ma chuyen xe da ton tai, vui long nhap lai.\n");
            continue;
        }
        strcpy(newTrip.tripId, temp);
        break;
    }

    inputString("Nhap ten diem khoi hanh: ", newTrip.departure.name, sizeof(newTrip.departure.name));

    inputString("Nhap dia chi khoi hanh: ", newTrip.departure.address, sizeof(newTrip.departure.address));

    inputString("Nhap ten diem den: ", newTrip.destination.name, sizeof(newTrip.destination.name));

    inputString("Nhap dia chi diem den: ", newTrip.destination.address, sizeof(newTrip.destination.address));

    inputString("Nhap ngay gio chuyen xe: ", newTrip.date, sizeof(newTrip.date));

    while(1) {
        inputString("Nhap tong so ghe: ", temp, sizeof(temp));
        newTrip.totalSeats = atoi(temp);
        if (newTrip.totalSeats <= 0) {
            printf("Tong so ghe phai lon hon 0. Vui long nhap lai.\n");
        } else break;
    }
    newTrip.bookedSeats = 0;

    trips[tripCount++] = newTrip;
    printf("Them thanh cong!\n");
}

void updateTripInfo() {
    char tripId[20];
    inputString("Nhap ma chuyen xe can cap nhat: ", tripId, sizeof(tripId));

    int found = 0;
    for (int i = 0; i < tripCount; ++i) {
        if (strcmp(trips[i].tripId, tripId) == 0) {
            found = 1;

            inputString("Nhap thoi gian moi cho chuyen xe: ", trips[i].date, sizeof(trips[i].date));

            inputString("Nhap ten diem den moi: ", trips[i].destination.name, sizeof(trips[i].destination.name));

            inputString("Nhap dia chi diem den moi: ", trips[i].destination.address, sizeof(trips[i].destination.address));

            char temp[32];
            int newTotalSeats;
            while (1) {
                inputString("Nhap tong so ghe moi: ", temp, sizeof(temp));
                newTotalSeats = atoi(temp);
                if (newTotalSeats < trips[i].bookedSeats) {
                    printf("Tong so ghe moi khong duoc nho hon so ghe cu(%d).\n", trips[i].bookedSeats);
                } else if (newTotalSeats <= 0) {
                    printf("Tong so ghe moi phai lon hon 0.\n");
                } else {
                    trips[i].totalSeats = newTotalSeats;
                    break;
                }
            }
            printf("Cap nhat thanh cong!\n");
            break;
        }
    }
    if (!found) {
        printf("khong tim thay ma chuyen xe %s .\n", tripId);
    }
}

void bookTicket() {
    static struct Ticket tickets[MAXTICKETS]; 
    static int ticketCount = 0;

    if (tripCount == 0) {
        printf("Hien chua co chuyen xe nao de dat ve!\n");
        return;
    }

    printf("Danh sach cac chuyen xe:\n");
    for (int i = 0; i < tripCount; ++i) {
        printf("%d. Ma chuyen xe: %s | Khoi hanh: %s | Ðen: %s | Ghe trong: %d\n",
               i + 1, trips[i].tripId,
               trips[i].departure.name, trips[i].destination.name,
               trips[i].totalSeats - trips[i].bookedSeats);
    }

    int choice;
    char tempChoice[32];
    while (1) {
        inputString("Chon chuyen xe (nhap so thu tu): ", tempChoice, sizeof(tempChoice));
        choice = atoi(tempChoice);
        if (choice < 1 || choice > tripCount) {
            printf("Lua chon khong hop le!\n");
            continue;
        }
        break;
    }

    int selectedTrip = choice - 1;

    int availableSeats = trips[selectedTrip].totalSeats - trips[selectedTrip].bookedSeats;
    if (availableSeats <= 0) {
        printf("Khong con ghe trong cho chuyen xe nay!\n");
        return;
    }

    struct Ticket newTicket;
    strcpy(newTicket.tripId, trips[selectedTrip].tripId);

    // Nh?p thông tin hành khách
    inputString("Nhap ten hanh khach: ", newTicket.passenger.name, sizeof(newTicket.passenger.name));
    inputString("Nhap so dien thoai hanh khach: ", newTicket.passenger.phone, sizeof(newTicket.passenger.phone));

    int seatNumber;
    while (1) {
        char temp[20];
        printf("Nhap so ghe ban muon dat (1-%d): ", trips[selectedTrip].totalSeats);
        inputString("", temp, sizeof(temp));
        seatNumber = atoi(temp);

        int seatTaken = 0;
        for (int i = 0; i < ticketCount; ++i) {
            if (strcmp(tickets[i].tripId, newTicket.tripId) == 0 &&
                tickets[i].seatNumber == seatNumber) {
                seatTaken = 1;
                break;
            }
        }
        if (seatNumber < 1 || seatNumber > trips[selectedTrip].totalSeats) {
            printf("So ghe khong hop le.\n");
        } else if (seatTaken) {
            printf("So ghe nay da dc dat. Vui long chon ghe khac.\n");
        } else {
            newTicket.seatNumber = seatNumber;
            break;
        }
    }

    while (1) {
        char tempPrice[20];
        inputString("Nhap gia ve: ", tempPrice, sizeof(tempPrice));
        newTicket.price = atof(tempPrice);
        if (newTicket.price <= 0) {
            printf("Gia ve phai lon hon 0.\n");
            continue;
        }
        break;
    }

    newTicket.paymentStatus = 0; 

    inputString("Nhap ngay gio dat ve: ", newTicket.date, sizeof(newTicket.date));

    sprintf(newTicket.ticketId, "TICKET%03d", ticketCount + 1);

    tickets[ticketCount++] = newTicket;
    trips[selectedTrip].bookedSeats++;

    printf("Ðat ve thanh cong! Ma ve cua ban la: %s\n", newTicket.ticketId);
}
