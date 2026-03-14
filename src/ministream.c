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