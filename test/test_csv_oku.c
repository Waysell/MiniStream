#include <stdio.h>
#include "../src/ministream.h"
#include "../src/bellek_izci.h"


extern Sarki* csv_yukle(const char* dosya_yolu, int limit, int* toplam);

int main() {
    int toplam = 0;
    

    izci_sifirla();
    
    printf("CSV dosyasindan sarkilar yukleniyor...\n");
    

    Sarki* bas = csv_yukle("data/sarkilar.csv", 1000, &toplam);
    
    if (bas == NULL) {
        printf("HATA: Sarkilar yuklenemedi. 'data/sarkilar.csv' dosyasinin yerinde oldugundan emin olun.\n");
        return 1;
    }
    
  
    Sarki* curr = bas;
    while (curr != NULL) {
        Sarki* silinecek = curr;
        curr = curr->sonraki;
        
        /* ministream.c içindeki sarki_sil fonksiyonunu kullanarak siliyoruz */
        sarki_sil(silinecek); 
    }
    bellek_raporu_yazdir();
 
       
    return 0;
}