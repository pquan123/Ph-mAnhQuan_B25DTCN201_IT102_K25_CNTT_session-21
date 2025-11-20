#include <stdio.h>
#include <string.h>
struct Book {
    char id[20];
    char name[100];
    char author[50];
    float price;
    char category[50];
};
void inputBook(struct Book *b) {
    getchar();
    printf("Nhap ma sach: ");
    fgets(b->id, sizeof(b->id), stdin);

    printf("Nhap ten sach: ");
    fgets(b->name, sizeof(b->name), stdin);

    printf("Nhap tac gia: ");
    fgets(b->author, sizeof(b->author), stdin);

    printf("Nhap gia tien: ");
    scanf("%f", &b->price);
    getchar();

    printf("Nhap the loai: ");
    fgets(b->category, sizeof(b->category), stdin);
}
void showBooks(struct Book books[], int n) {
    printf("\n===== DANH SACH SACH =====\n");
    for (int i = 0; i < n; i++) {
        printf("\nSach %d:\n", i + 1);
        printf("Ma sach: %s", books[i].id);
        printf("Ten sach: %s", books[i].name);
        printf("Tac gia: %s", books[i].author);
        printf("Gia: %.2f\n", books[i].price);
        printf("The loai: %s", books[i].category);
    }
}
void addBookAt(struct Book books[], int *n) {
    int pos;
    printf("Nhap vi tri muon them (0 -> %d): ", *n);
    scanf("%d", &pos);

    if (pos < 0 || pos > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for (int i = *n; i > pos; i--) {
        books[i] = books[i - 1];
    }

    printf("\n=== Nhap thong tin sach moi ===\n");
    inputBook(&books[pos]);

    (*n)++;
    printf("Them sach thanh cong!\n");
}
void deleteBookByID(struct Book books[], int *n) {
    char id[20];
    getchar();
    printf("Nhap ma sach can xoa: ");
    fgets(id, sizeof(id), stdin);

    for (int i = 0; i < *n; i++) {
        if (strcmp(books[i].id, id) == 0) {
            for (int j = i; j < *n - 1; j++) {
                books[j] = books[j + 1];
            }
            (*n)--;
            printf("Xoa thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay ma sach!\n");
}
void updateBook(struct Book books[], int n) {
    char id[20];
    getchar();
    printf("Nhap ma sach can cap nhat: ");
    fgets(id, sizeof(id), stdin);

    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].id, id) == 0) {
            printf("\n=== Cap nhat thong tin ===\n");
            inputBook(&books[i]);
            printf("Cap nhat thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay ma sach!\n");
}
void sortByPrice(struct Book books[], int n, int type) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            int condition = (type == 1) ? (books[j].price > books[j + 1].price)
                                        : (books[j].price < books[j + 1].price);
            if (condition) {
                struct Book tmp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = tmp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}
void searchByName(struct Book books[], int n) {
    char name[100];
    getchar();
    printf("Nhap ten sach can tim: ");
    fgets(name, sizeof(name), stdin);

    printf("\n=== Ket qua tim kiem ===\n");
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(books[i].name, name) != NULL) {
            printf("Ma: %s", books[i].id);
            printf("Ten: %s", books[i].name);
            printf("Tac gia: %s", books[i].author);
            printf("Gia: %.2f\n", books[i].price);
            printf("The loai: %s\n", books[i].category);
            found = 1;
        }
    }
    if (!found) printf("Khong tim thay sach!\n");
}

int main() {
    struct Book books[100];
    int n = 0;
    int choice;

    do {
        printf("\n==== MENU ====\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma sach\n");
        printf("5. Cap nhat thong tin sach theo ma sach\n");
        printf("6. Sap xep sach theo gia (1: tang, 2: giam)\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Nhap so luong sach: ");
            scanf("%d", &n);
            for (int i = 0; i < n; i++) {
                printf("\nNhap sach %d:\n", i + 1);
                inputBook(&books[i]);
            }
            break;

        case 2:
            showBooks(books, n);
            break;

        case 3:
            addBookAt(books, &n);
            break;

        case 4:
            deleteBookByID(books, &n);
            break;

        case 5:
            updateBook(books, n);
            break;

        case 6: {
            int type;
            printf("Nhap kieu sap xep (1: tang, 2: giam): ");
            scanf("%d", &type);
            sortByPrice(books, n, type);
            break;
        }

        case 7:
            searchByName(books, n);
            break;

        case 8:
            printf("Thoat chuong trinh...\n");
            break;

        default:
            printf("Lua chon khong hop le!\n");
        }

    } while (choice != 8);

    return 0;
}

