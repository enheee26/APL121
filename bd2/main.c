
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_BUTE 100
#define MAX_ZAHIALGA 100

// Бүтээгдэхүүний бүтэц
typedef struct {
    char ner[50];
    int une;
    int uldegdel;
} Butegduun;

// Функцийн прототип
int buhelTooUnshih(char message[]);
void murUnshih(char message[], char text[], int size);
void ugugdulUnshih(Butegduun arr[], int *n);
void ugugdulHadgalakh(Butegduun arr[], int n);
void butegduunNemeh(Butegduun arr[], int *n);
void jagsaaltHarah(Butegduun arr[], int n);
void butegduunZasah(Butegduun arr[], int n);
void hailtByNer(Butegduun arr[], int n);
void eremblehUne(Butegduun arr[], int n);
double niitTulburRekurs(int une[], int too[], int n);
void zahialgaAvah(Butegduun arr[], int n,
                  int une[], int too[], int *zahialgaToo);
void tailanHarah(int une[], int too[], int n);

// Бүхэл тоо зөв унших функц
int buhelTooUnshih(char message[]) {
    char input[100];
    char *end;
    long number;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return 0;
        }

        number = strtol(input, &end, 10);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (end == input || *end != '\0' ||
            number < 0 || number > 100000000) {
            printf("Buruu orolt! Dahiad oruulna uu.\n");
        } else {
            return (int)number;
        }
    }
}

// Текст зөв унших функц
void murUnshih(char message[], char text[], int size) {
    printf("%s", message);

    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    }

    // Урт оролтын үлдэгдлийг цэвэрлэх
    if (strchr(text, '\0') != NULL &&
        strlen(text) == (size_t)(size - 1)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
}

// Файлаас бүтээгдэхүүн унших
void ugugdulUnshih(Butegduun arr[], int *n) {
    FILE *fp = fopen("butegduun.txt", "r");

    if (fp == NULL) {
        printf("Shine medeeleltei ehlej baina.\n");
        return;
    }

    *n = 0;

    while (*n < MAX_BUTE &&
           fscanf(fp, " %49[^|]|%d|%d",
                  arr[*n].ner,
                  &arr[*n].une,
                  &arr[*n].uldegdel) == 3) {
        (*n)++;
    }

    fclose(fp);
    printf("%d buteegdehuun file-aas unshlaa.\n", *n);
}

// Файлд бүтээгдэхүүн хадгалах
void ugugdulHadgalakh(Butegduun arr[], int n) {
    FILE *fp = fopen("butegduun.txt", "w");

    if (fp == NULL) {
        printf("File neeh aldaa!\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(fp, "%s|%d|%d\n",
                arr[i].ner,
                arr[i].une,
                arr[i].uldegdel);
    }

    fclose(fp);
    printf("Medeelel amjilttai hadgalagdlaa.\n");
}

// Шинэ бүтээгдэхүүн нэмэх
void butegduunNemeh(Butegduun arr[], int *n) {
    if (*n >= MAX_BUTE) {
        printf("Buteegdehuunii hemjee duursen!\n");
        return;
    }

    murUnshih("Buteegdehuunii ner: ",
              arr[*n].ner, 50);

    if (strlen(arr[*n].ner) == 0 ||
        strchr(arr[*n].ner, '|') != NULL) {
        printf("Ner buruu baina!\n");
        return;
    }

    arr[*n].une = buhelTooUnshih("Une: ");
    arr[*n].uldegdel = buhelTooUnshih("Uldegdel too: ");

    (*n)++;

    printf("Buteegdehuun amjilttai nemegdlee!\n");
}

// Бүтээгдэхүүний жагсаалт
void jagsaaltHarah(Butegduun arr[], int n) {
    if (n == 0) {
        printf("Buteegdehuun baihgui baina.\n");
        return;
    }

    printf("\n===== BUTEEGDEHUUNII JAGSAALT =====\n");
    printf("%-5s %-25s %-12s %-10s\n",
           "ID", "Ner", "Une", "Uldegdel");

    for (int i = 0; i < n; i++) {
        printf("%-5d %-25s %-12d %-10d\n",
               i + 1,
               arr[i].ner,
               arr[i].une,
               arr[i].uldegdel);
    }
}

// Бүтээгдэхүүний мэдээлэл засах
void butegduunZasah(Butegduun arr[], int n) {
    jagsaaltHarah(arr, n);

    if (n == 0) return;

    int id = buhelTooUnshih("Zasah buteegdehuunii ID: ");

    if (id < 1 || id > n) {
        printf("Buruu ID baina!\n");
        return;
    }

    int i = id - 1;

    murUnshih("Shine ner: ", arr[i].ner, 50);

    if (strlen(arr[i].ner) == 0 ||
        strchr(arr[i].ner, '|') != NULL) {
        printf("Ner buruu baina!\n");
        return;
    }

    arr[i].une = buhelTooUnshih("Shine une: ");
    arr[i].uldegdel = buhelTooUnshih("Shine uldegdel: ");

    printf("Medeelel amjilttai shinechlegdlee!\n");
}

// Нэрээр хайх
void hailtByNer(Butegduun arr[], int n) {
    char ner[50];
    int oldson = 0;

    murUnshih("Haih buteegdehuunii ner: ", ner, 50);

    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].ner, ner) == 0) {
            printf("\nOldloo!\n");
            printf("Ner: %s\n", arr[i].ner);
            printf("Une: %d tugrug\n", arr[i].une);
            printf("Uldegdel: %d\n", arr[i].uldegdel);
            oldson = 1;
        }
    }

    if (!oldson) {
        printf("Iim buteegdehuun oldsongui.\n");
    }
}

// Үнээр өсөх дарааллаар эрэмбэлэх
void eremblehUne(Butegduun arr[], int n) {
    Butegduun temp;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].une > arr[j + 1].une) {
                strcpy(temp.ner, arr[j].ner);
                temp.une = arr[j].une;
                temp.uldegdel = arr[j].uldegdel;

                strcpy(arr[j].ner, arr[j + 1].ner);
                arr[j].une = arr[j + 1].une;
                arr[j].uldegdel = arr[j + 1].uldegdel;

                strcpy(arr[j + 1].ner, temp.ner);
                arr[j + 1].une = temp.une;
                arr[j + 1].uldegdel = temp.uldegdel;
            }
        }
    }

    printf("Uneer usuh daraallaar eremblegdlee!\n");
    jagsaaltHarah(arr, n);
}

// Рекурсив функцээр нийт төлбөр бодох
double niitTulburRekurs(int une[], int too[], int n) {
    if (n == 0) {
        return 0;
    }

    return une[n - 1] * too[n - 1]
           + niitTulburRekurs(une, too, n - 1);
}

// Захиалга авах
void zahialgaAvah(Butegduun arr[], int n,
                  int une[], int too[], int *zahialgaToo) {
    if (n == 0) {
        printf("Buteegdehuun baihgui baina!\n");
        return;
    }

    int id, shirheg;
    int urgeljluuleh = 1;

    while (urgeljluuleh == 1) {
        jagsaaltHarah(arr, n);

        id = buhelTooUnshih("Buteegdehuunii ID: ");

        if (id < 1 || id > n) {
            printf("Buruu ID baina!\n");
            continue;
        }

        int i = id - 1;

        shirheg = buhelTooUnshih("Heden shirheg avah ve: ");

        if (shirheg <= 0 || shirheg > arr[i].uldegdel) {
            printf("Uldegdel hureltsehgui baina!\n");
        } else if (*zahialgaToo >= MAX_ZAHIALGA) {
            printf("Zahialgiin hemjee duursen!\n");
            break;
        } else {
            une[*zahialgaToo] = arr[i].une;
            too[*zahialgaToo] = shirheg;

            (*zahialgaToo)++;
            arr[i].uldegdel -= shirheg;

            printf("%s zahialagdlaa!\n", arr[i].ner);
        }

        urgeljluuleh = buhelTooUnshih(
            "Dahin buteegdehuun avah bol 1, bolih bol 0: ");

        if (urgeljluuleh != 1) {
            break;
        }
    }
}

// Борлуулалтын тайлан
void tailanHarah(int une[], int too[], int n) {
    if (n == 0) {
        printf("Odoogoor zahialga baihgui.\n");
        return;
    }

    printf("\n===== BORLUULALTIIN TAILAN =====\n");

    for (int i = 0; i < n; i++) {
        printf("%d. Une: %d, Too: %d, Niit: %d tugrug\n",
               i + 1, une[i], too[i], une[i] * too[i]);
    }

    printf("--------------------------------\n");
    printf("Niit borluulalt: %.0f tugrug\n",
           niitTulburRekurs(une, too, n));
    printf("Zahialgiin mur: %d\n", n);
}

// Үндсэн програм
int main() {
    Butegduun buteegdehuun[MAX_BUTE];
    int une[MAX_ZAHIALGA];
    int too[MAX_ZAHIALGA];

    int n = 0;
    int zahialgaToo = 0;
    int songolt;

    ugugdulUnshih(buteegdehuun, &n);

    do {
        printf("\n========== COFFEE SHOP POS ==========\n");
        printf("1. Buteegdehuun nemeh\n");
        printf("2. Buteegdehuunii jagsaalt\n");
        printf("3. Buteegdehuun zasah\n");
        printf("4. Nerээр haih\n");
        printf("5. Uneer erembleh\n");
        printf("6. Zahialga avah\n");
        printf("7. Borluulaltiin tailan\n");
        printf("0. Garah\n");
        printf("=====================================\n");

        songolt = buhelTooUnshih("Songoltoo oruulna uu: ");

        switch (songolt) {
            case 1:
                butegduunNemeh(buteegdehuun, &n);
                break;
            case 2:
                jagsaaltHarah(buteegdehuun, n);
                break;
            case 3:
                butegduunZasah(buteegdehuun, n);
                break;
            case 4:
                hailtByNer(buteegdehuun, n);
                break;
            case 5:
                eremblehUne(buteegdehuun, n);
                break;
            case 6:
                zahialgaAvah(buteegdehuun, n,
                             une, too, &zahialgaToo);
                break;
            case 7:
                tailanHarah(une, too, zahialgaToo);
                break;
            case 0:
                ugugdulHadgalakh(buteegdehuun, n);
                printf("Program duuslaa. Bayarlalaa!\n");
                break;
            default:
                printf("Buruu songolt! Dahiad oroldono uu.\n");
        }

    } while (songolt != 0);

    return 0;
}