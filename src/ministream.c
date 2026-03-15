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