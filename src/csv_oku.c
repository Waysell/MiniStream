/* csv_oku.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ministream.h"
#include "bellek_izci.h"

/* Yardımcı: CSV satırından belirli bir alanı çıkar.
   Kaggle CSV'sinde alanlar virgülle ayrılır.
   Tırnakla sarılmış alanlar olabilir. */
static void csv_alan_oku(const char* satir, int alan_no, char* hedef, int max_uzunluk) {
    int alan = 0;
    int i = 0;
    int tirnak_icinde = 0;

    /* İstenen alan numarasına kadar ilerle */
    while (alan < alan_no && satir[i] != '\0') {
        if (satir[i] == '"') tirnak_icinde = !tirnak_icinde;
        else if (satir[i] == ',' && !tirnak_icinde) alan++;
        i++;
    }

    /* Alanı oku */
    int j = 0;
    tirnak_icinde = 0;
    while (satir[i] != '\0' && j < max_uzunluk - 1) {
        if (satir[i] == '"') {
            tirnak_icinde = !tirnak_icinde;
            i++; // Tırnak karakterini atla
            continue;
        }
        if (satir[i] == ',' && !tirnak_icinde) break;
        hedef[j++] = satir[i++];
    }
    hedef[j] = '\0';
}

Sarki* csv_yukle(const char* dosya_yolu, int limit, int* toplam) {
    FILE* f = fopen(dosya_yolu, "r");
    if (!f) {
        printf("HATA: %s acilamadi!\n", dosya_yolu);
        return NULL;
    }

    char satir[2048]; /* Kaggle CSV satırları uzun olabilir */
    fgets(satir, sizeof(satir), f); /* ilk satır başlık, atla */

    Sarki* bas = NULL;
    *toplam = 0;

    while (fgets(satir, sizeof(satir), f) && *toplam < limit) {
        Sarki* s = (Sarki*)izlenen_malloc(sizeof(Sarki));
        s->id = *toplam;
        s->ref_sayisi = 0;
        s->sonraki = bas;

        /* Kaggle CSV kolon sırası:
           0:id, 1:name, 2:album, 3:album_id, 4:artists, ...
           20:duration_ms, ..., 22:year, 23:release_date */
           
        csv_alan_oku(satir, 1, s->baslik, 100);    /* name */
        csv_alan_oku(satir, 2, s->album, 100);     /* album */
        csv_alan_oku(satir, 4, s->sanatci, 100);   /* artists */

        char gecici[32];
        csv_alan_oku(satir, 20, gecici, 32);        /* duration_ms */
        s->sure_sn = atoi(gecici) / 1000;

        csv_alan_oku(satir, 22, gecici, 32);        /* year */
        s->yil = atoi(gecici);

        bas = s;
        (*toplam)++;
    }

    fclose(f);
    printf("%d sarki yuklendi: %s\n", *toplam, dosya_yolu);
    return bas;
}