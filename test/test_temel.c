/* test/test_temel.c */
#include <stdio.h>
#include <string.h>
#include "../src/ministream.h"
#include "../src/bellek_izci.h"

/* Geçti / Kaldı yazdıran yardımcı makro */
#define TEST(isim, kosul) \
    do { \
        if (kosul) { printf("  ✓ %s\n", isim); } \
        else       { printf("  X %s - BASARISIZ\n", isim); } \
    } while(0)

/* --- Test 1: Şarkı oluşturma --- */
void test_sarki_olustur() {
    printf("\n[TEST] sarki_olustur\n");
    izci_sifirla();

    Sarki* s = sarki_olustur(1, "Bohemian Rhapsody", 
                             "Queen", "A Night at the Opera", 354);

    TEST("sarki NULL degil",             s != NULL);
    TEST("id dogru",                     s->id == 1);
    TEST("baslik dogru",                 strcmp(s->baslik, "Bohemian Rhapsody") == 0);
    TEST("ref_sayisi baslangicta 0",     s->ref_sayisi == 0);
    TEST("1 malloc yapildi",             izci_malloc_sayisi() == 1);

    izlenen_free(s, sizeof(Sarki));
    TEST("SIZINTI yok",                  aktif_bellek() == 0);
}





int main() {
    printf("===== MiniStream Birim Testleri =====\n");
    test_sarki_olustur();
    //test_liste_sarki_ekle();
    //test_ref_sayisi();
    printf("\n=====================================\n");
    return 0;
}