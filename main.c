/* PROGRAM ArsipDataKendaraan008(Untuk Github) */
/* An explanation of the program, which contains a brief description
of the problem that will be resolved, including the input and output.*/

/* DECLARATION: */
/* all names that are used globally declared here */
#include <stdio.h>
#include <conio.h>

typedef struct {
    int id;
    char plat[100];
    char jenis[100];
    int tahun;
} Kendaraan;

void tambahKendaraan1() {
    /* DECLARATION */
    Kendaraan kendaraanRec;
    FILE *KendaraanFile;

    /* ALGORITHM */
    KendaraanFile = fopen("KendaraanFile.dat", "ab"); // append benar
    printf("\n\n*** TAMBAH DATA KENDARAAN ***\n\n");
    printf("ID Kendaraan (999 untuk stop) : ");
    scanf("%d", &kendaraanRec.id);

    while (kendaraanRec.id != 999) {
        printf("Nomor Plat      : ");
        fflush(stdin);
        fgets(kendaraanRec.plat, sizeof(kendaraanRec.plat), stdin);
        kendaraanRec.plat[strcspn(kendaraanRec.plat, "\n")] = 0;
        printf("Jenis Kendaraan : "); scanf("%s", kendaraanRec.jenis);
        printf("Tahun Produksi  : "); scanf("%d", &kendaraanRec.tahun);

        fwrite(&kendaraanRec, sizeof(kendaraanRec), 1, KendaraanFile);

        printf("\nID Kendaraan : ");
        scanf("%d", &kendaraanRec.id);
    }
    fclose(KendaraanFile);
}

void tambahKendaraan() {
    /* DECLARATION */
    Kendaraan kendaraanRec;
    FILE *KendaraanFile;

    /* ALGORITHM */
    printf("\n\n*** TAMBAH DATA KENDARAAN ***\n\n");
    KendaraanFile = fopen("KendaraanFile.dat", "wb");
    printf("ID Kendaraan    : "); scanf("%d", &kendaraanRec.id);
    while (kendaraanRec.id != 999) {
        printf("Nomor Plat      : "); scanf("%s", &kendaraanRec.plat);
        printf("Jenis Kendaraan : "); scanf("%s", &kendaraanRec.jenis);
        printf("Tahun Produksi  : "); scanf("%d", &kendaraanRec.tahun);
        fwrite(&kendaraanRec, sizeof(kendaraanRec), 1, KendaraanFile);
        printf("ID Kendaraan    : "); scanf("%d", &kendaraanRec.id);
    }
    fclose(KendaraanFile);
}

void ubahKendaraan() {
    /* DECLARATION */
    FILE *KendaraanFile;
    FILE *temp;
    Kendaraan kendaraanRec;
    int targetID;
    int found = 0;

    /* ALGORITHM */
    printf("\n\n*** UBAH DATA KENDARAAN ***\n\n");
    printf("ID Kendaraan : "); scanf("%d", &targetID);

    KendaraanFile = fopen("KendaraanFile.dat", "rb");
    temp = fopen("temp.dat", "wb");
    while (fread(&kendaraanRec, sizeof(kendaraanRec), 1, KendaraanFile) == 1) {
        if (kendaraanRec.id == targetID) {
            printf("Plat baru : ");
            fflush(stdin);
            fgets(kendaraanRec.plat, sizeof(kendaraanRec.plat), stdin);
            kendaraanRec.plat[strcspn(kendaraanRec.plat, "\n")] = 0;
            found = 1;
        }
        fwrite(&kendaraanRec, sizeof(kendaraanRec), 1, temp);
    }

    fclose(KendaraanFile);
    fclose(temp);

    remove("KendaraanFile.dat");
    rename("temp.dat", "KendaraanFile.dat");

    if (found)
        printf("Data Kendaraan berhasil diperbaharui!\n");
    else
        printf("Data Kendaraan dengan ID %d tidak ditemukan!\n", targetID);
}

void hapusKendaraan() {
    /* DECLARATION */
    FILE *KendaraanFile;
    FILE *temp;
    Kendaraan kendaraanRec;
    int targetID;
    int found = 0;

    printf("\n\n*** HAPUS DATA KENDARAAN ***\n\n");
    printf("ID Kendaraan yang ingin dihapus: ");
    scanf("%d", &targetID);

    KendaraanFile = fopen("KendaraanFile.dat", "rb");
    temp = fopen("temp.dat", "wb");
    while (fread(&kendaraanRec, sizeof(kendaraanRec), 1, KendaraanFile) == 1) {
        if (kendaraanRec.id == targetID) {
            found = 1; // skip = tidak ditulis ke file baru
            continue;
        }
        fwrite(&kendaraanRec, sizeof(kendaraanRec), 1, temp);
    }

    fclose(KendaraanFile);
    fclose(temp);

    remove("KendaraanFile.dat");
    rename("temp.dat", "KendaraanFile.dat");

    if (found)
        printf("Data berhasil dihapus!\n");
    else
        printf("Data tidak ditemukan!\n");
}

void printKendaraan() {
    /* DECLARATION: */
    FILE *KendaraanFile;
    Kendaraan kendaraanRec;

    /* ALGORITHM */
    printf("\n\n*** LIHAT DATA KENDARAAN ***\n\n");
    KendaraanFile = fopen("KendaraanFile.dat", "rb");
    while (fread(&kendaraanRec, sizeof(kendaraanRec), 1, KendaraanFile) == 1) {
        printf("ID Kendaraan    : %d\n", kendaraanRec.id);
        printf("Nomor Plat      : %s\n", kendaraanRec.plat);
        printf("Jenis Kendaraan : %s\n", kendaraanRec.jenis);
        printf("Tahun Produksi  : %d\n\n", kendaraanRec.tahun);
    }
    fclose(KendaraanFile);
}

void main() {
    /* DECLARATION: */
    int a;

    /* ALGORITHM */
    do {
        printf("****** DATA KENDARAAN ******\n\n");
        printf("[1] Tambah data kendaraan\n");
        printf("[2] Lihat data kendaraan\n");
        printf("[3] Ubah data kendaraan\n");
        printf("[4] Hapus data kendaraan\n");
        printf("[5] Keluar Program\n");
        printf("Pilih menu : "); scanf("%d", &a);

        switch (a) {
            case 1 :
                tambahKendaraan1();
                break;

            case 2 :
                printKendaraan();
                break;

            case 3 :
                ubahKendaraan();
                break;

            case 4 :
                hapusKendaraan();
                break;

            case 5 : printf("Terima kasih telah menggunakan program!");break;

            default: printf("Pilihan tidak valid!");break;
        }
    }while (a != 5);
    getch();
}