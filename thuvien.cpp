#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

struct Date {
    int day, month, year;
};

struct Book {
    int bookID;
    char title[50];
    char author[50];
    int publishYear;
    int quantity;
};

struct Borrow {
    int borrowID;
    int bookID;
    struct Date borrowDate;
    struct Date borrowReturn;
    char borrowerName[50];
    int status;
};

struct Book books[100];
int totalBooks = 0;

struct Borrow borrows[100];
int totalBorrows = 0;

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void inputRequiredText(char *buffer, int size, const char *prompt) {
    while (1) {
        printf("%s", prompt);
        fgets(buffer, size, stdin);
        
        buffer[strcspn(buffer, "\n")] = '\0';

        if (strlen(buffer) == 0) {
            printf("Gia tri khong duoc de trong!\n");
            continue;
        }

        int isWhitespaceOnly = 1;
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (!isspace((unsigned char)buffer[i])) {
                isWhitespaceOnly = 0; 
                break;
            }
        }
        
        if (isWhitespaceOnly) {
            printf("Gia tri khong duoc de trong hoac chi chua khoang trang! Vui long nhap lai.\n");
            continue;
        }
        break; 
    }
}

int inputRequiredInt(const char *prompt, int minVal, int maxVal) {
    char buffer[50];
    int val;
    while (1) {
        printf("%s", prompt);
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0';

        if (sscanf(buffer, "%d", &val) == 1) {
            if (val >= minVal && val <= maxVal) {
                return val;
            }
            printf("Gia tri khong hop le! Vui long nhap so trong khoang tu %d den %d.\n", minVal, maxVal);
        } else {
            printf("Gia tri khong hop le! Vui long nhap so nguyen.\n");
        }
    }
}

int inputChoice() {
    return inputRequiredInt("Nhap lua chon: ", 0, 99);
}

int isLeap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int isValidDate(struct Date date) {
    if (date.year < 1900 || date.year > 2100 || date.month < 1 || date.month > 12 || date.day < 1) {
        return 0;
    }
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (date.month == 2) {
        if (isLeap(date.year)) return date.day <= 29;
        return date.day <= 28;
    }
    return date.day <= daysInMonth[date.month];
}

struct Date inputDate(const char *prompt) {
    struct Date date;
    char buffer[50];
    while (1) {
        printf("%s (dd/mm/yyyy): ", prompt);

        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0';

        if (strlen(buffer) == 0) {
            printf("Khong duoc de trong!\n");
            continue;
        }

        if (sscanf(buffer, "%d/%d/%d", &date.day, &date.month, &date.year) == 3) {
            if (isValidDate(date)) return date;
            printf("Ngay thang khong hop le! Vui long nhap lai.\n");
        } else {
            printf("Dinh dang ngay khong dung! Vui long nhap lai (dd/mm/yyyy).\n");
        }
    }
}

int compareDates(struct Date d1, struct Date d2) {
    if (d1.year != d2.year) return d1.year - d2.year;
    if (d1.month != d2.month) return d1.month - d2.month;
    return d1.day - d2.day;
}

void printDate(struct Date date) {
    printf("%02d/%02d/%d", date.day, date.month, date.year);
}

int findBookIndex(int id) {
    for (int i = 0; i < totalBooks; i++) {
        if (books[i].bookID == id) return i;
    }
    return -1;
}

void inputBook(struct Book books[], int *totalBooks){
    int n;
    n = inputRequiredInt("Nhap vao so luong sach muon them: ", 1, 100);

    for (int i = 0; i < n; i++) {
        printf("\nNhap vao cuon sach thu %d\n", i + 1);

        while (1) {
            books[*totalBooks].bookID = inputRequiredInt("Nhap vao ID cuon sach: ", 1, 99999);
            if (findBookIndex(books[*totalBooks].bookID) == -1) break;
            printf("ID sach da ton tai! Vui long nhap ID khac.\n");
        }

        inputRequiredText(books[*totalBooks].title, sizeof(books[*totalBooks].title),
                             "Nhap vao tieu de cuon sach: ");

        inputRequiredText(books[*totalBooks].author, sizeof(books[*totalBooks].author),
                             "Nhap vao tac gia cuon sach: ");

        books[*totalBooks].publishYear = inputRequiredInt("Nhap vao nam xuat ban: ", 1000, 2100);

        books[*totalBooks].quantity = inputRequiredInt("Nhap vao so luong sach: ", 0, 9999);

        (*totalBooks)++;
    }
}

void updateBook(struct Book books[], int totalBooks){
	int id, found = -1;

	id = inputRequiredInt("Nhap vao ID cuon sach muon cap nhat: ", 1, 99999);

	found = findBookIndex(id);
	if(found == -1){
		printf("Khong tim thay sach!\n");
		return;
	}
	inputRequiredText(books[found].title, sizeof(books[found].title),
                 "Nhap tieu de moi: ");

	inputRequiredText(books[found].author, sizeof(books[found].author),
                 "Nhap tac gia moi: ");

	books[found].publishYear = inputRequiredInt("Nhap nam xuat ban moi: ", 1000, 2100);

	books[found].quantity = inputRequiredInt("Nhap so luong moi: ", 0, 9999);

	printf("Cap nhat thanh cong!\n");
}

void printBookHeader() {
    printf("| %-5s | %-30s | %-20s | %-8s | %-10s |\n",
           "ID", "TIEU DE", "TAC GIA", "NAM XB", "SO LUONG");
    printf("--------------------------------------------------------------------------------------------------\n");
}
void printBookDetails(struct Book book) {
    printf("| %-5d | %-30s | %-20s | %-8d | %-10d |\n",
           book.bookID,
           book.title,
           book.author,
           book.publishYear,
           book.quantity);
}

void displayBooks(struct Book books[], int totalBooks){
    if(totalBooks == 0){
        printf("Danh sach sach rong!\n");
        return;
    }

    int itemsPerPage = 5;
    int currentPage = 1;
    int totalPages = (totalBooks + itemsPerPage - 1) / itemsPerPage;
    char choice_char;

    while(1){
        printf("\n=================================== DANH SACH SACH (Trang %d/%d) ===================================\n",
               currentPage, totalPages);
        printBookHeader();

        int start = (currentPage - 1) * itemsPerPage;
        int end = start + itemsPerPage;
        if(end > totalBooks) end = totalBooks;

        for(int i = start; i < end; i++) printBookDetails(books[i]);

        printf("--------------------------------------------------------------------------------------------------\n");
        printf("Nhap lua chon: (N) Trang tiep theo | (P) Trang truoc | (E) Thoat\n");
        printf("--------------------------------------------------------------------------------------------------\n");

        char buffer[50];
        inputRequiredText(buffer, sizeof(buffer), "Lua chon: ");
        choice_char = toupper(buffer[0]);


        if(choice_char == 'N'){
            if(currentPage < totalPages) currentPage++;
            else printf("Dang o trang cuoi!\n");
        }
        else if(choice_char == 'P'){
            if(currentPage > 1) currentPage--;
            else printf("Dang o trang dau!\n");
        }
        else if(choice_char == 'E') break;
        else printf("Khong hop le!\n");
    }
}

int isBookCurrentlyBorrowed(int bookID) {
    for (int i = 0; i < totalBorrows; i++) {
        if (borrows[i].bookID == bookID && borrows[i].status == 0) {
            return 1;
        }
    }
    return 0;
}

void deleteBooks(struct Book books[], int *totalBooks) {
    if (*totalBooks == 0) {
        printf("Danh sach sach hien dang rong, khong the xoa!\n");
        return;
    }
    int id, found = -1;

    id = inputRequiredInt("Nhap vao ID cuon sach muon xoa: ", 1, 99999);

    found = findBookIndex(id);

    if (found == -1) {
        printf("Khong tim thay sach co ID %d!\n", id);
        return;
    }

    if (isBookCurrentlyBorrowed(id)) {
        printf("Khong the xoa sach vi co nguoi dang muon!\n");
        return;
    }

    for (int i = found; i < *totalBooks - 1; i++) books[i] = books[i + 1];
    (*totalBooks)--;

    printf("Da xoa sach co ID %d thanh cong!\n", id);
}

void searchBook(struct Book books[], int totalBooks) {
    if (totalBooks == 0) {
        printf("Danh sach sach hien dang rong, khong the tim kiem!\n");
        return;
    }

    char searchKey[50];
    inputRequiredText(searchKey, sizeof(searchKey), "Nhap tu khoa tim kiem theo TIEU DE: ");

    char lowerSearchKey[50];
    for (int i = 0; searchKey[i]; i++) lowerSearchKey[i] = tolower(searchKey[i]);
    lowerSearchKey[strlen(searchKey)] = '\0';

    printf("\n==================================== KET QUA TIM KIEM ============================================\n");
    printBookHeader();
    int found = 0;

    for (int i = 0; i < totalBooks; i++) {
        char lowerTitle[50];
        for (int j = 0; books[i].title[j]; j++) lowerTitle[j] = tolower(books[i].title[j]);
        lowerTitle[strlen(books[i].title)] = '\0';

        if (strstr(lowerTitle, lowerSearchKey) != NULL) {
            printBookDetails(books[i]);
            found = 1;
        }
    }
    printf("--------------------------------------------------------------------------------------------------\n");

    if (!found) {
        printf("Khong tim thay cuon sach nao voi tu khoa '%s'.\n", searchKey);
    }
}

void menuBook(){
    int choice;
    do{
        printf("\n|---------------- QUAN LY SACH ---------------|\n");
        printf("|                1.Them moi sach              |\n");
		printf("|                2.Cap nhat sach              |\n");
		printf("|                3.Hien thi danh sach         |\n");
		printf("|                4.Xoa thong tin sach         |\n");
        printf("|                5.Tim kiem sach              |\n");
		printf("|                0.Tro ve menu chinh          |\n");
        printf("|---------------------------------------------|\n");

        choice = inputChoice();

        switch(choice){
            case 1: inputBook(books, &totalBooks); break;
            case 2: updateBook(books, totalBooks); break;
            case 3: displayBooks(books, totalBooks); break;
            case 4: deleteBooks(books, &totalBooks); break;
            case 5: searchBook(books, totalBooks); break;
            case 0: return;
            default: printf("Lua chon khong hop le!\n"); break;
        }
    }while(1);
}

void addBorrow() {
    if (totalBooks == 0) {
        printf("Khong co sach trong thu vien, khong the tao phieu muon!\n");
        return;
    }

    struct Borrow newBorrow;

    newBorrow.borrowID = inputRequiredInt("\nNhap vao ID phieu muon: ", 1, 99999);

    int bookIndex = -1;
    while (1) {
        newBorrow.bookID = inputRequiredInt("Nhap vao ID cuon sach muon muon: ", 1, 99999);

        bookIndex = findBookIndex(newBorrow.bookID);
        if (bookIndex == -1) {
            printf("Khong tim thay sach voi ID %d!\n", newBorrow.bookID);
            continue;
        }
        if (books[bookIndex].quantity > 0) break;
        printf("Sach '%s' da het! Khong the muon.\n", books[bookIndex].title);
    }
    inputRequiredText(newBorrow.borrowerName, sizeof(newBorrow.borrowerName),
                 "Nhap vao ten nguoi muon: ");

    newBorrow.borrowDate = inputDate("Nhap ngay muon");
    newBorrow.borrowReturn = inputDate("Nhap ngay hen tra");

    if (compareDates(newBorrow.borrowReturn, newBorrow.borrowDate) <= 0) {
        printf("Loi: Ngay hen tra phai sau ngay muon. Huy tao phieu.\n");
        return;
    }

    newBorrow.status = 0; 
    books[bookIndex].quantity--; 
    borrows[totalBorrows++] = newBorrow;

    printf("\nTao phieu muon thanh cong! Sach '%s' da duoc cho muon.\n", books[bookIndex].title);
    printf("So luong con lai: %d\n", books[bookIndex].quantity);
}

void printBorrowHeader() {
    printf("| %-5s | %-7s | %-30s | %-15s | %-10s | %-10s | %-10s |\n",
           "ID PM", "ID Sach", "TEN SACH", "NGUOI MUON", "NGAY MUON", "NGAY TRA", "TRANG THAI");
    printf("------------------------------------------------------------------------------------------------------------------\n");
}

void printBorrowDetails(struct Borrow borrow) {
    int bookIndex = findBookIndex(borrow.bookID);
    char bookTitle[50];
    if (bookIndex != -1) {
        strncpy(bookTitle, books[bookIndex].title, 50);
        bookTitle[49] = '\0'; 
    } else {
        strncpy(bookTitle, "Khong tim thay", 50);
        bookTitle[49] = '\0';
    }

    printf("| %-5d | %-7d | %-30s | %-15s | ",
           borrow.borrowID, borrow.bookID, bookTitle, borrow.borrowerName);
    printDate(borrow.borrowDate);
    printf(" | ");
    printDate(borrow.borrowReturn);
    printf(" | %-10s |\n", borrow.status == 0 ? "Dang muon" : "Da tra");
}

void displayBorrows(struct Borrow borrows[], int totalBorrows) {
    if (totalBorrows == 0) {
        printf("Danh sach phieu muon rong!\n");
        return;
    }

    int itemsPerPage = 10;
    int currentPage = 1;
    int totalPages = (totalBorrows + itemsPerPage - 1) / itemsPerPage;
    char choice_char;

    while (1) {
        printf("\n=================================== DANH SACH PHIEU MUON (Trang %d/%d) =============================================\n",
               currentPage, totalPages);
        printBorrowHeader();

        int start = (currentPage - 1) * itemsPerPage;
        int end = start + itemsPerPage;
        if (end > totalBorrows) end = totalBorrows;

        for (int i = start; i < end; i++) printBorrowDetails(borrows[i]);

        printf("------------------------------------------------------------------------------------------------------------------\n");
        printf("Nhap lua chon: (N) Trang tiep theo | (P) Trang truoc | (E) Thoat\n");
        printf("------------------------------------------------------------------------------------------------------------------\n");

        char buffer[50];
        inputRequiredText(buffer, sizeof(buffer), "Lua chon: ");
        choice_char = toupper(buffer[0]);


        if (choice_char == 'N') {
            if (currentPage < totalPages) currentPage++;
            else printf("Dang o trang cuoi!\n");
        }
        else if (choice_char == 'P') {
            if (currentPage > 1) currentPage--;
            else printf("Dang o trang dau!\n");
        }
        else if (choice_char == 'E') break;
        else printf("Khong hop le!\n");
    }
}

void returnBook() {
    if (totalBorrows == 0) {
        printf("Khong co phieu muon nao de tra sach.\n");
        return;
    }

    int borrowID = inputRequiredInt("Nhap vao ID phieu muon can tra: ", 1, 99999);
    int borrowIndex = -1;

    for (int i = 0; i < totalBorrows; i++) {
        if (borrows[i].borrowID == borrowID) {
            borrowIndex = i;
            break;
        }
    }

    if (borrowIndex == -1) {
        printf("Khong tim thay phieu muon co ID %d.\n", borrowID);
        return;
    }

    if (borrows[borrowIndex].status == 1) {
        printf("Phieu muon ID %d da duoc tra truoc do.\n", borrowID);
        return;
    }

    borrows[borrowIndex].status = 1;
    int bookIndex = findBookIndex(borrows[borrowIndex].bookID);

    if (bookIndex != -1) {
        books[bookIndex].quantity++;
        printf("\nSach '%s' da duoc tra thanh cong!\n", books[bookIndex].title);
        printf("So luong con lai: %d\n", books[bookIndex].quantity);
    } else {
        printf("\nSach da duoc tra thanh cong, nhung khong tim thay thong tin sach de cap nhat so luong.\n");
    }

    printf("Cap nhat trang thai phieu muon ID %d sang 'Da tra' thanh cong.\n", borrowID);
}

void menuBorrow(){
    int choice;
    do{
        printf("\n|----------------QUAN LY PHIEU MUON----------------|\n");
        printf("|                1.Them phieu muon                 |\n");
		printf("|                2.Tra sach                        |\n");
		printf("|                3.Hien thi danh sach phieu muon   |\n");
		printf("|                0.Tro ve menu chinh               |\n");
		printf("|--------------------------------------------------|\n");

        choice = inputChoice();

        switch(choice){
            case 1: addBorrow(); break;
            case 2: returnBook(); break;
            case 3: displayBorrows(borrows, totalBorrows); break;
            case 0: return;
            default: printf("Lua chon khong hop le!\n"); break;
        }
    }while(1);
}

void initializeDefaultBooks() {
    struct Book default_books[] = {
        {101, "Lap Trinh C Co Ban", "Nguyen Van A", 2010, 5},
        {102, "Toan Cao Cap 1", "Tran Thi B", 2015, 8},
        {103, "Vat Ly Dai Cuong", "Le Van C", 2008, 3},
        {104, "Kinh Te Vi Mo", "Pham Van D", 2020, 10},
        {105, "Lich Su Viet Nam", "Doan Thi E", 1999, 15},
        {106, "Tri Tue Nhan Tao", "Hoang Van F", 2023, 2},
        {107, "Cac Thuat Toan Co Ban", "Vu Thi G", 2018, 7},
        {108, "Mang May Tinh", "Duong Van H", 2012, 4},
        {109, "Co Hoc Luong Tu", "Nguyen Thi I", 2005, 1},
        {110, "Tai Chinh Doanh Nghiep", "Bui Van K", 2021, 6},
        {111, "Hoc Tieng Anh Co Ban", "Trinh Van L", 2017, 12},
        {112, "Van Hoc Hien Dai", "Dinh Thi M", 2019, 9},
        {113, "Thiet Ke Web", "Phan Van N", 2022, 5},
        {114, "Du Lieu Lon", "Cao Thi P", 2023, 3},
        {115, "Khoa Hoc Du Lieu", "Mai Van Q", 2024, 2},
        {116, "Quan Ly Du An", "Luu Thi R", 2016, 8},
        {117, "Marketing So", "Quach Van S", 2021, 4},
        {118, "Phan Tich Thiet Ke", "Dang Thi T", 2013, 6},
        {119, "Nghe Thuat Ban Hang", "Chu Van U", 2014, 11},
        {120, "Giai Tich", "Ngo Thi V", 2007, 7}
    };

    int num_to_add = sizeof(default_books) / sizeof(default_books[0]);
    for (int i = 0; i < num_to_add; i++) {
        books[totalBooks++] = default_books[i];
    }
}

int main(){
    initializeDefaultBooks();

    int choice;
    do{
        printf("\n|---------------------- QUAN LY THU VIEN-------------------------|\n");
        printf("|                        1.Quan ly sach                          |\n");
		printf("|                        2.Quan ly phieu muon                    |\n");
		printf("|                        3.Thoat                                 |\n");
        printf("|----------------------------------------------------------------|\n");

        choice = inputChoice();

        switch(choice){
            case 1: menuBook(); break;
            case 2: menuBorrow(); break;
            case 3: printf("Da thoat khoi chuong trinh\n"); return 0;
            default: printf("Lua chon khong hop le!\n"); break;
        }
    }while(1);
}
