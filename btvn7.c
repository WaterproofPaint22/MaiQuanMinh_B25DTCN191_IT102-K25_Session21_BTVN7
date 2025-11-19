#include <stdio.h>
#include <string.h>
typedef struct {
    char code[20];
    char name[100];
    char author[50];
    float price;
    char genre[30];
} Book;

Book books[100];
int n = 0;
void displayMenu() {
    printf("\n\tMENU\n");
    printf("1. Nhap so luong va thong tin sach.\n");
    printf("2. Hien thi thong tin sach.\n");
    printf("3. Them sach vao vi tri.\n");
    printf("4. Xoa sach theo ma sach.\n");
    printf("5. Cap nhat thong tin sach theo ma sach.\n");
    printf("6. Sap xep sach theo gia (tang/giam).\n");
    printf("7. Tim kiem sach theo ten sach.\n");
    printf("8. Thoat\n");
    printf("Lua chon cua ban: ");
}
void inputBooks() {
    printf("Nhap so luong sach: ");
    scanf("%d", &n);
    getchar();
    for (int i = 0; i < n; i++) {
        printf("Sach %d:\n", i + 1);
        printf("Ma sach: ");
        fgets(books[i].code, sizeof(books[i].code), stdin);
        books[i].code[strcspn(books[i].code, "\n")] = 0;
        printf("Ten sach: ");
        fgets(books[i].name, sizeof(books[i].name), stdin);
        books[i].name[strcspn(books[i].name, "\n")] = 0;
        printf("Tac gia: ");
        fgets(books[i].author, sizeof(books[i].author), stdin);
        books[i].author[strcspn(books[i].author, "\n")] = 0;
        printf("Gia tien: ");
        scanf("%f", &books[i].price);
        getchar();
        printf("The loai: ");
        fgets(books[i].genre, sizeof(books[i].genre), stdin);
        books[i].genre[strcspn(books[i].genre, "\n")] = 0;
    }
}
void displayBooks() {
    if (n == 0) {
        printf("Khong co sach nao.\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("Sach %d:\n", i + 1);
        printf("Ma sach: %s\n", books[i].code);
        printf("Ten sach: %s\n", books[i].name);
        printf("Tac gia: %s\n", books[i].author);
        printf("Gia tien: %.2f\n", books[i].price);
        printf("The loai: %s\n", books[i].genre);
        printf("\n");
    }
}
void addBookAtPosition() {
    if (n >= 100) {
        printf("Mang da day.\n");
        return;
    }
    int pos;
    printf("Nhap vi tri them (0-%d): ", n);
    scanf("%d", &pos);
    getchar();
    if (pos < 0 || pos > n) {
        printf("Vi tri khong hop le.\n");
        return;
    }
    for (int i = n; i > pos; i--) {
        books[i] = books[i - 1];
    }
    printf("Nhap thong tin sach moi:\n");
    printf("Ma sach: ");
    fgets(books[pos].code, sizeof(books[pos].code), stdin);
    books[pos].code[strcspn(books[pos].code, "\n")] = 0;
    printf("Ten sach: ");
    fgets(books[pos].name, sizeof(books[pos].name), stdin);
    books[pos].name[strcspn(books[pos].name, "\n")] = 0;
    printf("Tac gia: ");
    fgets(books[pos].author, sizeof(books[pos].author), stdin);
    books[pos].author[strcspn(books[pos].author, "\n")] = 0;
    printf("Gia tien: ");
    scanf("%f", &books[pos].price);
    getchar();
    printf("The loai: ");
    fgets(books[pos].genre, sizeof(books[pos].genre), stdin);
    books[pos].genre[strcspn(books[pos].genre, "\n")] = 0;
    n++;
}
void deleteBookByCode() {
    char code[20];
    printf("Nhap ma sach can xoa: ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].code, code) == 0) {
            for (int j = i; j < n - 1; j++) {
                books[j] = books[j + 1];
            }
            n--;
            printf("Da xoa sach.\n");
            return;
        }
    }
    printf("Khong tim thay ma sach.\n");
}
void updateBookByCode() {
    char code[20];
    printf("Nhap ma sach can cap nhat: ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].code, code) == 0) {
            printf("Nhap thong tin moi:\n");
            printf("Ten sach: ");
            fgets(books[i].name, sizeof(books[i].name), stdin);
            books[i].name[strcspn(books[i].name, "\n")] = 0;
            printf("Tac gia: ");
            fgets(books[i].author, sizeof(books[i].author), stdin);
            books[i].author[strcspn(books[i].author, "\n")] = 0;
            printf("Gia tien: ");
            scanf("%f", &books[i].price);
            getchar();
            printf("The loai: ");
            fgets(books[i].genre, sizeof(books[i].genre), stdin);
            books[i].genre[strcspn(books[i].genre, "\n")] = 0;
            printf("Da cap nhat.\n");
            return;
        }
    }
    printf("Khong tim thay ma sach.\n");
}
void sortBooksByPrice() {
    int order;
    printf("Sap xep theo gia:\n");
    printf("1. Tang dan\n");
    printf("2. Giam dan");
    scanf("%d", &order);
    getchar();
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((order == 1 && books[i].price > books[j].price) ||
                (order == 2 && books[i].price < books[j].price)) {
                Book temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }
    printf("Da sap xep.\n");
}
void searchBooksByName() {
    char name[100];
    printf("Nhap ten sach can tim: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(books[i].name, name) != NULL) {
            printf("Sach %d:\n", i + 1);
            printf("Ma sach: %s\n", books[i].code);
            printf("Ten sach: %s\n", books[i].name);
            printf("Tac gia: %s\n", books[i].author);
            printf("Gia tien: %.2f\n", books[i].price);
            printf("The loai: %s\n", books[i].genre);
            printf("\n");
            found = 1;
        }
    }
    if (!found) {
        printf("Khong tim thay sach.\n");
    }
}
int main() {
    int choice;
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar();
        switch (choice) {
            case 1:
                inputBooks();
                break;
            case 2:
                displayBooks();
                break;
            case 3:
                addBookAtPosition();
                break;
            case 4:
                deleteBookByCode();
                break;
            case 5:
                updateBookByCode();
                break;
            case 6:
                sortBooksByPrice();
                break;
            case 7:
                searchBooksByName();
                break;
            case 8:
                printf("Thoat chuong trinh.\n");
                return 0;
            default:
                printf("Lua chon khong hop le.\n");
        }
    }
    return 0;
}