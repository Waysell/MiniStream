/* test/test_ref_sayisi_olmasa.c */
#include <stdio.h>
#include "../src/ministream.h"
#include "../src/bellek_izci.h"

int main() {
    printf("=== SORU 3: Use-After-Free Simülasyonu ===\n");
    izci_sifirla();


    Sarki* s = sarki_olustur(99, "Hayalet Sarki", "CDILI", "Tehlike Albumu", 180);
    CalmaListesi* l1 = liste_olustur(1, "Ev Listesi");
    CalmaListesi* l2 = liste_olustur(2, "Spor Listesi");

    liste_sarki_ekle(l1, s);
    liste_sarki_ekle(l2, s);
    printf("[+] Sarki l1 ve l2'ye eklendi.\n");


    printf("[-] Sarki l1'den cikariliyor ve aninda FREE ediliyor...\n");
    liste_sarki_cikar(l1, 0);
    izlenen_free(s, sizeof(Sarki));

  
    printf("[!] l2 listesinden ayni sarkiya erisilmeye calisiliyor:\n");
    

    printf("Okunan Baslik: %s\n", l2->sarkilar[0]->baslik); 


    liste_temizle(l1);
    liste_temizle(l2);

    return 0;
}