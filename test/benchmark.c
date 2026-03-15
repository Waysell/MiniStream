/* test/benchmark.c */

#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "../src/ministream.h"
#include "../src/bellek_izci.h"
#include "../src/linked_list.h"
#include "../src/hash_map.h"


Sarki* veri_uret_liste(int n) {
    Sarki* bas = NULL;
    for (int i = n - 1; i >= 0; i--) {
        Sarki* s = sarki_olustur(i, "Benchmark", "Sanatci", "Album", 180);
        s->sonraki = bas;
        bas = s;
    }
    return bas;
}

HashMap* veri_uret_map(int n) {
    HashMap* map = hashmap_olustur();
    for (int i = 0; i < n; i++) {
        Sarki* s = sarki_olustur(i, "Benchmark", "Sanatci", "Album", 180);
        hashmap_ekle(map, s);
    }
    return map;
}


double ms_olc(struct timespec t1, struct timespec t2) {
    return (t2.tv_sec - t1.tv_sec) * 1000.0 + (t2.tv_nsec - t1.tv_nsec) / 1e6;
}

void benchmark_arama(int n_sarki) {
    struct timespec t1, t2;
    srand(20);

    /* --- Linked list --- */
    izci_sifirla();
    Sarki* bas = veri_uret_liste(n_sarki);
    
    clock_gettime(CLOCK_MONOTONIC, &t1);
    for (int i = 0; i < 1000; i++) {
        sarki_ara_liste(bas, rand() % n_sarki);
    }
    clock_gettime(CLOCK_MONOTONIC, &t2);
    
    double liste_ms = ms_olc(t1, t2);
    liste_temizle_hepsi(bas); 

    /* --- Hash map --- */
    izci_sifirla();
    HashMap* map = veri_uret_map(n_sarki);
    
    clock_gettime(CLOCK_MONOTONIC, &t1);
    for (int i = 0; i < 1000; i++) {
        sarki_ara_map(map, rand() % n_sarki);
    }
    clock_gettime(CLOCK_MONOTONIC, &t2);
    
    double map_ms = ms_olc(t1, t2);
    hashmap_temizle(map);

    printf("| %8d | %10.3f ms | %10.3f ms | %7.1fx |\n",
           n_sarki, liste_ms, map_ms,
           liste_ms > 0 ? liste_ms / map_ms : 0);
}

int main() {
    printf("\n=== ARAMA BENCHMARK (1000 sorgu) ===\n");
    printf("| N sarki  | LinkedList  | HashMap     | Fark    |\n");
    printf("|----------|-------------|-------------|---------|\n");
    
    int boyutlar[] = {100, 1000, 10000, 100000};
    for (int i = 0; i < 4; i++) {
        benchmark_arama(boyutlar[i]);
    }
    
    return 0;
}