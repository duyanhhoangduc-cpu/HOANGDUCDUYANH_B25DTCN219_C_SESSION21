#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Book {
    int id;
    char title[100];
    char author[50];
    float price;
    char category[50];
};

void inputBooks(struct Book books[], int *n) {
    printf("Nhap so luong sach: ");
    scanf("%d", n);
    getchar();
    for (int i = 0; i < *n; i++) {
        printf("\nSach %d\n", i + 1);
        printf("Ma sach: ");
        scanf("%d", &books[i].id);
        getchar();
        printf("Ten sach: ");
        fgets(books[i].title, sizeof(books[i].title), stdin);
        books[i].title[strcspn(books[i].title, "\n")] = '\0';
        printf("Tac gia: ");
        fgets(books[i].author, sizeof(books[i].author), stdin);
        books[i].author[strcspn(books[i].author, "\n")] = '\0';
        printf("Gia tien: ");
        scanf("%f", &books[i].price);
        getchar();
        printf("The loai: ");
        fgets(books[i].category, sizeof(books[i].category), stdin);
        books[i].category[strcspn(books[i].category, "\n")] = '\0';
    }
}
void displayBooks(struct Book books[], int n) {
    if (n == 0) {
        printf("\nKhong co sach nao!\n");
        return;
    }
    printf("\nDanh sach sach:\n");
    for (int i = 0; i < n; i++) {
        printf("\nSach %d:\n", i + 1);
        printf("Ma sach: %d\n", books[i].id);
        printf("Ten sach: %s\n", books[i].title);
        printf("Tac gia: %s\n", books[i].author);
        printf("Gia tien: %.2f\n", books[i].price);
        printf("The loai: %s\n", books[i].category);
    }
}

void insertBook(struct Book books[], int *n) {
    int pos;
    printf("Nhap vi tri can them: ");
    scanf("%d", &pos);
    getchar();

    if (pos < 0 || pos > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for (int i = *n; i > pos; i--) {
        books[i] = books[i - 1];
    }

    printf("Nhap thong tin sach moi:\n");

    printf("Ma sach: ");
    scanf("%d", &books[pos].id);
    getchar();
    printf("Ten sach: ");
    fgets(books[pos].title, sizeof(books[pos].title), stdin);
    books[pos].title[strcspn(books[pos].title, "\n")] = '\0';

    printf("Tac gia: ");
    fgets(books[pos].author, sizeof(books[pos].author), stdin);
    books[pos].author[strcspn(books[pos].author, "\n")] = '\0';
    printf("Gia tien: ");
    scanf("%f", &books[pos].price);
    getchar();

    printf("The loai: ");
    fgets(books[pos].category, sizeof(books[pos].category), stdin);
    books[pos].category[strcspn(books[pos].category, "\n")] = '\0';

    (*n)++;
}

void deleteBook(struct Book books[], int *n) {
    int id, pos = -1;
    printf("Nhap ma sach can xoa: ");
    scanf("%d", &id);

    for (int i = 0; i < *n; i++) {
        if (books[i].id == id) {
            pos = i;
            break;
        }
    }
    if (pos == -1) {
        printf("Khong tim thay sach!\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++) {
        books[i] = books[i + 1];
    }
    (*n)--;
    printf("Da xoa sach!\n");
}

void updateBook(struct Book books[], int n) {
    int id, pos = -1;
    printf("Nhap ma sach can cap nhat: ");
    scanf("%d", &id);
    getchar();
    for (int i = 0; i < n; i++) {
        if (books[i].id == id) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("Khong tim thay sach!\n");
        return;
    }

    printf("Nhap ten moi: ");
    fgets(books[pos].title, sizeof(books[pos].title), stdin);
    books[pos].title[strcspn(books[pos].title, "\n")] = '\0';
    printf("Nhap tacs gia moi: ");
    fgets(books[pos].author, sizeof(books[pos].author), stdin);
    books[pos].author[strcspn(books[pos].author, "\n")] = '\0';

    printf("Nhap gia tien moi: ");
    scanf("%f", &books[pos].price);
    getchar();

    printf("Nhap the loai moi: ");
    fgets(books[pos].category, sizeof(books[pos].category), stdin);
    books[pos].category[strcspn(books[pos].category, "\n")] = '\0';

    printf("Cap nhata thanh cong!\n");
}

void sortBooks(struct Book books[], int n, int order) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int cond = (order == 1) ?
                       (books[i].price > books[j].price) :
                       (books[i].price < books[j].price);

            if (cond) {
                struct Book temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }
    printf("Sap xep thanhf cong!\n");
}

void searchByName(struct Book books[], int n) {
    char key[100];
    getchar();
    printf("Nhap ten sach can tim: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].title, key) == 0) {
            printf("\nTim thay sach:\n");
            printf("Ma sach: %d\n", books[i].id);
            printf("Ten sach: %s\n", books[i].title);
            printf("Tac gia: %s\n", books[i].author);
            printf("Gia tien: %.2f\n", books[i].price);
            printf("The loai: %s\n", books[i].category);
            return;
        }
    }

    printf("Khong tim thay sach!\n");
}

int main() {
    struct Book books[100];
    int n = 0, choice;

    while (1) {
        printf("\n----- MENU -----\n");
        printf("1. Nhap thongg tin sach\n");
        printf("2. Hiene thi thong tidn sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoaa sach theo ma\n");
        printf("5. Cap nhat thong tin sach\n");
        printf("6. Sap xepe sach theo gia\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: inputBooks(books, &n); break;
            case 2: displayBooks(books, n); break;
            case 3: insertBook(books, &n); break;
            case 4: deleteBook(books, &n); break;
            case 5: updateBook(books, n); break;
            case 6: 
                printf("1. Tang\n2. Giam\nNhap lua chon: ");
                int order; 
                scanf("%d", &order);
                sortBooks(books, n, order);
                break;
            case 7: searchByName(books, n); break;
            case 8: return 0;
            default: printf("Lua chon khong hop le!\n");
        }
    }
}

