#include <stdio.h>

struct student {
    char model[50];
    int year;
    char price[15];
};

int main() {
    int n;
    printf("Nhap so xe: ");
    scanf("%d", &n);
    getchar();

    struct student cars[n];

    for (int i = 0; i < n; i++) {
        printf("\nNhap thong tin xe %d:\n", i + 1);

        printf("Nhap mau xe: ");
        fgets(cars[i].model, sizeof(cars[i].model), stdin);

        printf("Nhap nam san xuat: ");
        scanf("%d", &cars[i].year);
        getchar();

        printf("Nhap gia xe: ");
        fgets(cars[i].price, sizeof(cars[i].price), stdin);
    }

    printf("\n===== danh sach xe =====\n");
    for (int i = 0; i < n; i++) {
        printf("\nXe %d:\n", i + 1);
        printf("Mau xe: %s", cars[i].model);
        printf("Nam SX: %d\n", cars[i].year);
        printf("Gia xe: %s", cars[i].price);
    }

    return 0;
}

