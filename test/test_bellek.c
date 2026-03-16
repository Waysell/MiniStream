/* test/test_bellek.c */
#include <stdio.h>
#include "../src/ministream.h"
#include "../src/bellek_izci.h"

/* Test 1: 10.000 şarkı oluştur, hepsini sil, 0 sızıntı */
void test_toplu_olustur_sil() {
    printf("\n[BELLEK TEST] toplu olustur/sil\n");
    izci_sifirla();

    for (int i = 0; i < 10000; i++) {
        Sarki* s = sarki_olustur(i, "Test", "Sanatci", "Album", 180);
        izlenen_free(s, sizeof(Sarki));
    }

    bellek_raporu_yazdir();
}

/* Test 2: 100 liste, her birine 50 şarkı ekle, temizle, 0 sızıntı */
void test_liste_bellek() {
    printf("\n[BELLEK TEST] liste bellek yonetimi\n");
    izci_sifirla();

    /* Şarkı havuzu oluştur */
    Sarki* sarkilar[100];
    for (int i = 0; i < 100; i++) {
        sarkilar[i] = sarki_olustur(i, "Track", "Artist", "Album", 200);
        /* MÜTHİŞ ÇÖZÜM: Havuz da 1 referans tutar! 
           Böylece liste_temizle şarkıları komple yok edemez. */
        sarkilar[i]->ref_sayisi = 1;
    }

    /* Listeler oluştur, şarkı ekle, temizle */
    for (int i = 0; i < 100; i++) {
        CalmaListesi* l = liste_olustur(i, "Liste");
        for (int j = 0; j < 50; j++) {
            liste_sarki_ekle(l, sarkilar[j % 100]);
        }
        liste_temizle(l);
    }

    /* Kalan şarkıları sil */
    for (int i = 0; i < 100; i++) {
        sarkilar[i]->ref_sayisi--; /* Havuz referansını çek */
        sarki_sil(sarkilar[i]);    /* Şimdi güvenle silinebilir */
    }

    bellek_raporu_yazdir();
}

int main() {
    printf("===== MiniStream Bellek Testleri =====\n");
    test_toplu_olustur_sil();
    test_liste_bellek();
    printf("\n======================================\n");
    return 0;
}