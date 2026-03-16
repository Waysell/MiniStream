/* src/ministream.c */
#include <stdio.h>
#include <string.h>
#include "ministream.h"
#include "bellek_izci.h"

Sarki* sarki_olustur(int id, const char* baslik, const char* sanatci, const char* album, int sure) {

    Sarki* s = (Sarki*)izlenen_malloc(sizeof(Sarki));
    
    if (s == NULL) {
        printf("Şarkı oluşturulamadı, bellek hatası\n");
        return NULL;
    }

    s->id = id;
    
    strncpy(s->baslik, baslik, sizeof(s->baslik) - 1);
    s->baslik[sizeof(s->baslik) - 1] = '\0'; 
    
    strncpy(s->sanatci, sanatci, sizeof(s->sanatci) - 1);
    s->sanatci[sizeof(s->sanatci) - 1] = '\0';
    
    strncpy(s->album, album, sizeof(s->album) - 1);
    s->album[sizeof(s->album) - 1] = '\0';
    
    s->sure_sn = sure;
    s->yil = 0;
    
    
    s->ref_sayisi = 0;
    s->sonraki = NULL;

    return s;
}

CalmaListesi* liste_olustur(int id, const char* isim) {

    CalmaListesi* liste = (CalmaListesi*)izlenen_malloc(sizeof(CalmaListesi));
    if (!liste) {
        printf("Liste oluşturulamadı, bellek hatası\n");
        return NULL;
    }

    liste->id = id;
    strncpy(liste->isim, isim, sizeof(liste->isim) - 1);
    liste->isim[sizeof(liste->isim) - 1] = '\0';
    
    liste->sarki_sayisi = 0;
    liste->kapasite = 10; 

   
    liste->sarkilar = (Sarki**)izlenen_malloc(liste->kapasite * sizeof(Sarki*));
    
    if (!liste->sarkilar) {
        printf("Listedeki şarkılar için yer oluşturulamadı, bellek hatası\n");

        izlenen_free(liste, sizeof(CalmaListesi));
        return NULL;
    }

    return liste;
}

void liste_temizle(CalmaListesi* liste) {
    if (liste == NULL) return;

  
    for (int i = 0; i < liste->sarki_sayisi; i++) {
        if (liste->sarkilar[i] != NULL) {
            liste->sarkilar[i]->ref_sayisi--;
            
            if (liste->sarkilar[i]->ref_sayisi == 0) {
                izlenen_free(liste->sarkilar[i], sizeof(Sarki));
            }
        }
    }

  
    if (liste->sarkilar != NULL) {
        izlenen_free(liste->sarkilar, liste->kapasite * sizeof(Sarki*));
    }

    
    izlenen_free(liste, sizeof(CalmaListesi));
}

int liste_sarki_ekle(CalmaListesi* liste, Sarki* sarki) {
    if (liste == NULL || sarki == NULL) return -1;

    if (liste->sarki_sayisi >= liste->kapasite) {
        int yeni_kapasite = liste->kapasite * 2;
        
        Sarki** yeni_dizi = (Sarki**)izlenen_malloc(yeni_kapasite * sizeof(Sarki*));
        if (yeni_dizi == NULL) return -1;
        
        for (int i = 0; i < liste->sarki_sayisi; i++) {
            yeni_dizi[i] = liste->sarkilar[i];
        }
        
        izlenen_free(liste->sarkilar, liste->kapasite * sizeof(Sarki*));
        
        liste->sarkilar = yeni_dizi;
        liste->kapasite = yeni_kapasite;
    }

    liste->sarkilar[liste->sarki_sayisi++] = sarki;
    sarki->ref_sayisi++;
    
    return 0;
}
void liste_sarki_cikar(CalmaListesi* liste, int idx) {
  
    if (liste == NULL || idx < 0 || idx >= liste->sarki_sayisi) return;

   
    liste->sarkilar[idx]->ref_sayisi--;

    liste->sarkilar[idx] = liste->sarkilar[--liste->sarki_sayisi];
}


int sarki_sil(Sarki* sarki) {
    if (sarki == NULL) return -1;

    if (sarki->ref_sayisi > 0) {
        printf("UYARI: '%s' hala %d listede kullaniliyor!\n", 
               sarki->baslik, sarki->ref_sayisi);
        return -1;
    }

    izlenen_free(sarki, sizeof(Sarki));
    return 0;
}