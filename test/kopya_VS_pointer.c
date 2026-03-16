/* test/kopya_VS_pointer.c */
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../src/ministream.h"
#include "../src/bellek_izci.h"


void liste_temizle_sarki_free_etme(CalmaListesi* liste) {
    if (liste == NULL) return;

  
    for (int i = 0; i < liste->sarki_sayisi; i++) {
        if (liste->sarkilar[i] != NULL) {
            liste->sarkilar[i]->ref_sayisi--;
        }
    }

  
    if (liste->sarkilar != NULL) {
        izlenen_free(liste->sarkilar, liste->kapasite * sizeof(Sarki*));
    }

    
    izlenen_free(liste, sizeof(CalmaListesi));
}


double ms_olc_deney(struct timespec t1, struct timespec t2) {
    return (t2.tv_sec - t1.tv_sec) * 1000.0 + (t2.tv_nsec - t1.tv_nsec) / 1e6;
}

void kopya_modeli_test(int n_sarki, int n_liste, int sarki_per_liste) {
    Sarki** havuz = (Sarki**)izlenen_malloc(n_sarki * sizeof(Sarki*));
    for (int i = 0; i < n_sarki; i++) {
        havuz[i] = sarki_olustur(i, "Kopya", "Sanatci", "Album", 200);
    }

    for (int i = 0; i < n_liste; i++) {
        CalmaListesi* liste = liste_olustur(i, "Liste");
        for (int j = 0; j < sarki_per_liste; j++) {
            Sarki* kopya = (Sarki*)izlenen_malloc(sizeof(Sarki));
            memcpy(kopya, havuz[rand() % n_sarki], sizeof(Sarki));
            kopya->ref_sayisi = 0;
            kopya->sonraki = NULL;
            
            /* İzleyiciyi bozmayan temiz realloc alternatifi */
            if (liste->sarki_sayisi >= liste->kapasite) {
                int yeni_kapasite = liste->kapasite * 2;
                Sarki** yeni_dizi = (Sarki**)izlenen_malloc(yeni_kapasite * sizeof(Sarki*));
                for(int k=0; k<liste->sarki_sayisi; k++) yeni_dizi[k] = liste->sarkilar[k];
                izlenen_free(liste->sarkilar, liste->kapasite * sizeof(Sarki*));
                liste->sarkilar = yeni_dizi;
                liste->kapasite = yeni_kapasite;
            }
            liste->sarkilar[liste->sarki_sayisi++] = kopya;
        }
        
        for(int k = 0; k < liste->sarki_sayisi; k++) {
            izlenen_free(liste->sarkilar[k], sizeof(Sarki));
        }
        izlenen_free(liste->sarkilar, liste->kapasite * sizeof(Sarki*));
        izlenen_free(liste, sizeof(CalmaListesi));
    }

    for (int i = 0; i < n_sarki; i++) izlenen_free(havuz[i], sizeof(Sarki));
    izlenen_free(havuz, n_sarki * sizeof(Sarki*));
}

void pointer_modeli_test(int n_sarki, int n_liste, int sarki_per_liste) {
    Sarki** havuz = (Sarki**)izlenen_malloc(n_sarki * sizeof(Sarki*));
    for (int i = 0; i < n_sarki; i++) {
        havuz[i] = sarki_olustur(i, "Pointer", "Sanatci", "Album", 200);
    }

    for (int i = 0; i < n_liste; i++) {
        CalmaListesi* liste = liste_olustur(i, "Liste");
        for (int j = 0; j < sarki_per_liste; j++) {
            liste_sarki_ekle(liste, havuz[rand() % n_sarki]);
        }
        liste_temizle_sarki_free_etme(liste);
    }

    for (int i = 0; i < n_sarki; i++) sarki_sil(havuz[i]);
    izlenen_free(havuz, n_sarki * sizeof(Sarki*));
}

void deney_calistir() {
    int N_SARKI = 10000, N_LISTE = 5000, SARKI_PER_LISTE = 50;
    struct timespec t1, t2;

    printf("=== KOPYA MODELİ ===\n");
    izci_sifirla();
    clock_gettime(CLOCK_MONOTONIC, &t1);
    kopya_modeli_test(N_SARKI, N_LISTE, SARKI_PER_LISTE);
    clock_gettime(CLOCK_MONOTONIC, &t2);
    double kopya_ms = ms_olc_deney(t1, t2);
    size_t kopya_bellek = izci_toplam_ayrildi();
    bellek_raporu_yazdir();
    printf("Süre   : %.2f ms\n\n", kopya_ms);

    printf("=== POİNTER MODELİ ===\n");
    izci_sifirla();
    clock_gettime(CLOCK_MONOTONIC, &t1);
    pointer_modeli_test(N_SARKI, N_LISTE, SARKI_PER_LISTE);
    clock_gettime(CLOCK_MONOTONIC, &t2);
    double pointer_ms = ms_olc_deney(t1, t2);
    size_t pointer_bellek = izci_toplam_ayrildi();
    bellek_raporu_yazdir();
    printf("Süre   : %.2f ms\n\n", pointer_ms);
    
    printf("--- KARŞILAŞTIRMA ---\n");
    if(pointer_bellek > 0) printf("Bellek farkı : %.1fx daha az\n", (double)kopya_bellek / pointer_bellek);
    if(pointer_ms > 0) printf("Hız farkı    : %.1fx daha hızlı\n", kopya_ms / pointer_ms);
}

int main() {
    srand(42); 
    deney_calistir();
    return 0;
}