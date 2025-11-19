#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//CREATE NEW DATA TYPE
typedef struct
{
    int  id;
    char plat[20];
    char jenisKendaraan[20];
    int  tahunProduksi;

}Kendaraan;

void tambahData();
void lihatData();
void ubahData();
void deleteData();

int main(void)
{
    int pilih;
    do
    {
        printf("\n****** DATA KENDARAAN ******\n");
        printf("[1].Tambah Data Kendaraan\n");
        printf("[2].Lihat Data Kendaraan\n");
        printf("[3].Ubah Data Kendaraan\n");
        printf("[4].Hapus Data Kendaraan\n");
        printf("[5].Keluar Program\n");
        printf("Pilih Menu : ");
        scanf("%d",&pilih);

        switch(pilih)
        {
        case 1: tambahData();
            break;
        case 2: lihatData();
            break;
        case 3: ubahData();
            break;
        case 4: deleteData();
            break;
        case 5: printf("Keluar Program");
            break;
        default: printf("Menu Tidak Valid");
        }
    }while(pilih!=5);

    //printf("Hello, World!\n");
    return 0;
}

void tambahData()
{
    FILE *fp = fopen("dataKendaraan.dat","ab");
    Kendaraan kendaraan;

    printf("\n****** TAMBAH DATA KENDARAAN ******\n");
    printf("ID KENDARAAN :");
    scanf("%d",&kendaraan.id);
    fflush(stdin);

    printf("MASUKKAN PLAT NOMOR :");
    fgets(kendaraan.plat,sizeof(kendaraan.plat) , stdin);
    kendaraan.plat[strcspn(kendaraan.plat,"\n")] = 0;

    printf("MASUKKAN JENIS KENDARAAN :");
    fgets(kendaraan.jenisKendaraan,sizeof(kendaraan.jenisKendaraan),stdin);
    kendaraan.jenisKendaraan[strcspn(kendaraan.jenisKendaraan,"\n")] = 0;

    printf("TAHUN PRODUKSI");
    scanf("%d",&kendaraan.tahunProduksi);

    fwrite(&kendaraan,sizeof(Kendaraan),1,fp);
    fclose(fp);
}

void lihatData()
{
    FILE *fp = fopen("dataKendaraan.dat","rb");
    Kendaraan kendaraan;

    printf("\n****** LIHAT DATA KENDARAAN ******\n");

    while (fread(&kendaraan,sizeof(Kendaraan),1,fp))
    {
       printf("\nID KENDARAAN     : %d\n" , kendaraan.id);
       printf("NOMOR PLAT       : %s\n" , kendaraan.plat);
       printf("JENIS KENDARAAN  : %s\n" , kendaraan.jenisKendaraan);
       printf("TAHUN PRODUDUKSI : %d\n" , kendaraan.tahunProduksi);
    }
    fclose(fp);
}

void ubahData()
{
    FILE *fp = fopen("dataKendaraan.dat","rb");
    FILE *temp = fopen("sementara.dat","wb");

    Kendaraan kendaraan;
    int id , found = 0;

    printf("\n****** UBAH DATA KENDARAAN ******\n");
    printf("ID KENDARAAN : ");
    scanf("%d",&id);
    fflush(stdin);

    while (fread(&kendaraan,sizeof(Kendaraan),1,fp))
    {
        if(kendaraan.id == id)
        {
            found = 1;

            printf("\nMASUKKAN NOMOR PLAT BARU ANDA :\n");
            fgets(kendaraan.plat,sizeof(kendaraan.plat) , stdin);
            kendaraan.plat[strcspn(kendaraan.plat , "\n")] = 0;

            printf(" DATA KENDARAAN ANDA DIPERBAHARUI");
        }
        fwrite(&kendaraan,sizeof(Kendaraan),1,temp);
    }
    fclose(fp);
    fclose(temp);

    remove("dataKendaraan.dat");
    rename("sementara.dat","dataKendaraan.dat");

    if (!found)
    {
        printf("DATA KENDARAAN DENGAN ID %d TIDAK DITEMUKAN\n " , id);
    }
}
void deleteData()
{
    FILE *fp = fopen("dataKendaraan.dat","rb");
    FILE *temp = fopen("sementara.dat","wb");

    Kendaraan kendaraan;
    int id , found = 0;

    printf("\n****** DELETE DATA KENDARAAN ******\n");
    printf("ID KENDARAAN : ");
    scanf("%d",&id);

    while (fread(&kendaraan,sizeof(Kendaraan),1,fp))
    {
        if(kendaraan.id == id)
        {
            found = 1;
            continue;
        }
        fwrite(&kendaraan,sizeof(Kendaraan),1,temp);
    }
    fclose(fp);
    fclose(temp);

    remove("dataKendaraan.dat");
    rename("sementara.dat","dataKendaraan.dat");

    if (found)
    {
        printf("DATA BERHASIL DI DELETE\n");
    }
    else
    {
        printf("ID TIDAK DITEMUKAN\n");
    }
}