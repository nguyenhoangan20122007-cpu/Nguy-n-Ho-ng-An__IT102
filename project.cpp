#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_ROOMS 100
#define MAX_BOOKINGS 500

typedef struct {
    char roomId[10];
    int type;
    double price;
    int status; // 0: Trong | 1: Dang o | 2: Bao tri
} Room;

typedef struct {
    char bookId[20];
    char roomId[10];
    char customerName[50];
    int days;
    double totalCost;
} Booking;

// ----------------------------------------------------------
// GLOBAL
// ----------------------------------------------------------

Room rooms[MAX_ROOMS];
int roomCount = 0;

Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;

// ----------------------------------------------------------
// UTILITY
// ----------------------------------------------------------

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int findRoomIndex(char roomId[]) {
    for (int i = 0; i < roomCount; i++) {
        if (strcmp(rooms[i].roomId, roomId) == 0)
            return i;
    }
    return -1;
}

void generateBookingId(char *id) {
    sprintf(id, "BK%03d", bookingCount + 1);
}

void getNonEmptyString(char *str, int size, const char *prompt) {
    while (1) {
        printf("%s", prompt);
        if (fgets(str, size, stdin) == NULL) {
            printf(" ? Loi nhap!\n");
            continue;
        }
        str[strcspn(str, "\n")] = 0;
        if (strlen(str) == 0) {
            printf(" ? Khong duoc de trong. Nhap lai!\n");
        } else return;
    }
}

// ----------------------------------------------------------
// NEW VALIDATION
// ----------------------------------------------------------

int getIntInRange(int min, int max, const char *prompt) {
    char buf[50];
    int val;

    while (1) {
        getNonEmptyString(buf, sizeof(buf), prompt);
        int ok = 1;
        for (int i = 0; i < strlen(buf); i++) {
            if (!isdigit((unsigned char)buf[i])) {
                ok = 0;
                break;
            }
        }

        if (!ok) {
            printf(" ? Chi duoc nhap so, khong duoc nhap chu hoac ky tu dac biet!\n");
            continue;
        }

        val = atoi(buf);

        if (val < min || val > max) {
            printf(" ? Gia tri phai tu %d den %d!\n", min, max);
            continue;
        }

        return val;
    }
}
int isValidName(const char *str) {
    int char_count = 0;
    for (int i = 0; i < strlen(str); i++) {
        unsigned char c = str[i];
                if (!isalpha(c) && !isspace(c)) {
            return 0; 
        }
                if (!isspace(c)) {
            char_count++;
        }
    }
        return char_count > 0; 
}


// ----------------------------------------------------------
// PAGING SUPPORT
// ----------------------------------------------------------

void waitPageInput(int *page, int totalPage) {
    char c;

    while (1) {
        printf("\nNhap '1'= trang sau | '2'= trang truoc | '0'= thoat ra: ");
        c = getchar();
        clearBuffer();

        if (c == ' ' || c == '\t') {
            printf("Khong duoc nhap khoang trang! Vui long nhap lai.\n");
            continue;
        }

        if (c == '1') {
            if (*page < totalPage - 1) (*page)++;
            break;
        }
        else if (c == '2') {
            if (*page > 0) (*page)--;
            break;
        }
        else if (c == '0') {
            *page = -1;
            break;
        }
        else {
            printf("Chi duoc nhap 0, 1 hoac 2! Nhap lai.\n");
        }
    }
}

// ----------------------------------------------------------
// F01 - ADD ROOM
// ----------------------------------------------------------

void addRoom() {
    Room r;
    char tempId[10];

    while (1) {
        getNonEmptyString(tempId, sizeof(tempId), "Nhap so phong (3-4 ky tu): ");
        if (strlen(tempId) < 3 || strlen(tempId) > 4) {
            printf(" ? Loi: So phong phai 3-4 ky tu!\n");
            continue;
        }
        int valid = 1;
        for (int i = 0; i < strlen(tempId); i++) {
            if (!isalnum((unsigned char)tempId[i])) {
                printf(" ? Loi: So phong chi duoc chua chu va so!\n");
                valid = 0;
                break;
            }
        }
        if (!valid) continue;

        if (findRoomIndex(tempId) != -1) {
            printf(" ? Loi: Phong %s da ton tai!\n", tempId);
            continue;
        }
        break;
    }

    strcpy(r.roomId, tempId);
    r.type = getIntInRange(1, 2, "Nhap loai phong (1=Don, 2=Doi): ");
    r.price = getIntInRange(1, 1000000000, "Nhap gia phong (>0): ");
    r.status = 0;

    rooms[roomCount++] = r;
    system("cls");
    printf(" ? Them phong thanh cong! Phong %s o trang thai TRONG.\n", r.roomId);
}

// ----------------------------------------------------------
// F02 - UPDATE ROOM
// ----------------------------------------------------------

void updateRoom() {
    char id[10];
    int idx;

    while (1) {
        getNonEmptyString(id, sizeof(id), "Nhap ma phong can cap nhat: ");
        idx = findRoomIndex(id);
        if (idx == -1) {
            printf(" ? Khong tim thay phong! Nhap lai.\n");
            continue;
        }
        break;
    }

    rooms[idx].type = getIntInRange(1, 2, "Nhap loai phong moi (1/2): ");
    rooms[idx].price = getIntInRange(1, 1000000000, "Nhap gia moi: ");
    system("cls");
    printf(" ? Cap nhat thanh cong!\n");
}

// ----------------------------------------------------------
// F03 - SET MAINTENANCE
// ----------------------------------------------------------

void setMaintenance() {
    char id[10];
    int idx;

    while (1) {
        getNonEmptyString(id, sizeof(id), "Nhap ma phong can bao tri: ");
        idx = findRoomIndex(id);

        if (idx == -1) {
            printf(" ? Khong tim thay phong! Nhap lai.\n");
            continue;
        }

        if (rooms[idx].status == 1) {
            printf(" ? Phong dang co nguoi o -> Khong the bao tri!\n");
            continue;
        }

        break;
    }

    rooms[idx].status = 2;
    system("cls");
    printf(" ? Da dua phong %s vao bao tri.\n", id);
}

// ----------------------------------------------------------
// F04 - DISPLAY ROOMS (PAGING)
// ----------------------------------------------------------

void displayRooms() {
    int perPage = 2;
    int page = 0;

    if (roomCount == 0) {
        system("cls");
        printf("Danh sach phong trong!\n");
        return;
    }

    int totalPage = (roomCount + perPage - 1) / perPage;

    while (page != -1) {
        system("cls");

        printf("=========== DANH SACH PHONG (Trang %d/%d) ===========\n",
               page + 1, totalPage);
        printf("%-10s %-10s %-10s %-10s\n", "MaPhong", "Loai", "Gia", "TrangThai");

        int start = page * perPage;
        int end = start + perPage;
        if (end > roomCount) end = roomCount;

        for (int i = start; i < end; i++) {
            printf("%-10s %-10d %-10.2lf %-10d\n",
                rooms[i].roomId,
                rooms[i].type,
                rooms[i].price,
                rooms[i].status
            );
        }

        waitPageInput(&page, totalPage);
    }

    system("cls");
}

// ----------------------------------------------------------
// F05 - FIND EMPTY ROOMS (PAGING)
// ----------------------------------------------------------

void findEmptyRooms() {
    int perPage = 2;
    int page = 0;

    int list[100], count = 0;
    for (int i = 0; i < roomCount; i++)
        if (rooms[i].status == 0) list[count++] = i;

    if (count == 0) {
        system("cls");
        printf("Khong co phong trong!\n");
        return;
    }

    int totalPage = (count + perPage - 1) / perPage;

    while (page != -1) {
        system("cls");
        printf("======= PHONG TRONG (Trang %d/%d) =======\n", page + 1, totalPage);
        printf("%-10s %-10s %-10s\n", "MaPhong", "Loai", "Gia");

        int start = page * perPage;
        int end = start + perPage;
        if (end > count) end = count;

        for (int i = start; i < end; i++) {
            int idx = list[i];
            printf("%-10s %-10d %-10.2lf\n",
                rooms[idx].roomId,
                rooms[idx].type,
                rooms[idx].price
            );
        }

        waitPageInput(&page, totalPage);
    }

    system("cls");
}

// ----------------------------------------------------------
// F06 - SORT BY PRICE (PAGING)
// ----------------------------------------------------------

void sortRoomsByPrice() {
    if (roomCount == 0) {
        system("cls");
        printf("Danh sach phong trong!\n");
        return;
    }

    for (int i = 0; i < roomCount - 1; i++)
        for (int j = i + 1; j < roomCount; j++)
            if (rooms[i].price > rooms[j].price) {
                Room tmp = rooms[i];
                rooms[i] = rooms[j];
                rooms[j] = tmp;
            }

    int perPage = 2;
    int page = 0;
    int totalPage = (roomCount + perPage - 1) / perPage;

    while (page != -1) {
        system("cls");

        printf("=== DANH SACH PHONG SAU KHI SAP XEP (Trang %d/%d) ===\n",
               page + 1, totalPage);

        printf("%-10s %-10s %-10s %-10s\n", "MaPhong", "Loai", "Gia", "TrangThai");

        int start = page * perPage;
        int end = start + perPage;
        if (end > roomCount) end = roomCount;

        for (int i = start; i < end; i++) {
            printf("%-10s %-10d %-10.2lf %-10d\n",
                rooms[i].roomId,
                rooms[i].type,
                rooms[i].price,
                rooms[i].status
            );
        }

        waitPageInput(&page, totalPage);
    }

    system("cls");
}

// ----------------------------------------------------------
// F07 - CHECK-IN
// ----------------------------------------------------------

void checkIn() {
    char roomId[10], name[50];
    int idx;
    int days;

    while (1) {
        getNonEmptyString(roomId, sizeof(roomId), "Nhap ma phong check-in: ");
        idx = findRoomIndex(roomId);
        if (idx == -1) {
            printf(" ? Phong khong ton tai. Nhap lai.\n");
            continue;
        }
        if (rooms[idx].status != 0) {
            printf(" ? Phong khong TRONG. Chon phong khac.\n");
            continue;
        }
        break;
    }

    while (1) {
        getNonEmptyString(name, sizeof(name), "Nhap ten khach hang: ");
        if (isValidName(name)) {
            break;
        }
        printf(" ? Loi: Ten chi duoc chua chu cai va khoang trang. Khong duoc chua so hoac ky tu dac biet!\n");
    }
    // ***********************************************

    days = getIntInRange(1, 365, "Nhap so ngay thue (1-365): ");

    double total = days * rooms[idx].price;

    Booking b;
    generateBookingId(b.bookId);
    strcpy(b.roomId, roomId);
    strcpy(b.customerName, name);
    b.days = days;
    b.totalCost = total;
    bookings[bookingCount++] = b;

    rooms[idx].status = 1;

    system("cls");
    printf(" ? Check-in thanh cong! Tong tien: %.2lf\n", total);
    printf("\nNhan Enter de quay ve menu...");
    getchar();
    system("cls");
}

// ----------------------------------------------------------
// F08 - VIEW BOOKINGS (PAGING)
// ----------------------------------------------------------

void viewBookings() {
    int perPage = 2;
    int page = 0;

    if (bookingCount == 0) {
        system("cls");
        printf("Chua co lich su thue.\n");
        return;
    }

    int totalPage = (bookingCount + perPage - 1) / perPage;

    while (page != -1) {
        system("cls");

        printf("=========== LICH SU THUE (Trang %d/%d) ===========\n",
               page + 1, totalPage);

        printf("%-8s %-10s %-20s %-5s %-10s\n",
               "ID", "Phong", "KhachHang", "Ngay", "TongTien");

        int start = page * perPage;
        int end = start + perPage;
        if (end > bookingCount) end = bookingCount;

        for (int i = start; i < end; i++) {
            printf("%-8s %-10s %-20s %-5d %-10.2lf\n",
                   bookings[i].bookId,
                   bookings[i].roomId,
                   bookings[i].customerName,
                   bookings[i].days,
                   bookings[i].totalCost);
        }

        waitPageInput(&page, totalPage);
    }

    system("cls");
}

// ----------------------------------------------------------
// F09 - VIEW MAINTENANCE ROOMS
// ----------------------------------------------------------

void viewMaintenanceRooms() {
    system("cls");

    int found = 0;
    printf("\n===== DANH SACH PHONG BAO TRI =====\n");

    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].status == 2) {
            printf("%-10s %-10d %-10.2lf %-10d\n",
                   rooms[i].roomId,
                   rooms[i].type,
                   rooms[i].price,
                   rooms[i].status);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong co phong nao dang bao tri.\n");
    }

    printf("\nBam enter de quay lai");
    getchar();
    system("cls");
}

// ----------------------------------------------------------
// MAIN MENU
// ----------------------------------------------------------

int main() {
    char choice[10];

    while (1) {
        printf("+=========================================+\n");
        printf("||          QUAN LY KHACH SAN            ||\n");
        printf("+=========================================+\n");
        printf("|| 1. Them phong                         ||\n");
        printf("|| 2. Cap nhat phong                     ||\n");
        printf("|| 3. Bao tri phong                      ||\n");
        printf("|| 4. Hien thi danh sach phong           ||\n");
        printf("|| 5. Tim phong trong                    ||\n");
        printf("|| 6. Sap xep phong theo gia             ||\n");
        printf("|| 7. Check-in                           ||\n");
        printf("|| 8. Xem lich su thue                   ||\n");
        printf("|| 9. Xem phong dang bao tri             ||\n");
        printf("|| 0. Thoat                              ||\n");
        printf("+=========================================+\n");

        getNonEmptyString(choice, sizeof(choice), "Nhap lua chon (0-9): ");

        if (strlen(choice) != 1 || choice[0] < '0' || choice[0] > '9') {
            system("cls");
            printf(" ? Lua chon khong hop le! Nhap lai.\n");
            continue;
        }

        switch (choice[0]) {
            case '1': addRoom();
                break;
            case '2': updateRoom();
                break;
            case '3': setMaintenance();
                break;
            case '4': displayRooms();
                break;
            case '5': findEmptyRooms();
                break;
            case '6': sortRoomsByPrice();
                break;
            case '7': checkIn();
                break;
            case '8': viewBookings();
                break;
            case '9': viewMaintenanceRooms();
                break;
            case '0': printf("Thoat...\n");
                exit(0);
        }
    }
}
