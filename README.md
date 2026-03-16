# MiniStream - Tasarım Raporu

**Öğrenci:** [Veysel YATKIN] - [2415501048]
**Tarih:** [16.03.2026]

## 1. Kopya Modeli vs Pointer Modeli

### Hipotez
Pointer modelinin, listelere eklenen her şarkı için bellekte yeni bir alan tahsis etmeyi (`malloc`) engelleyerek RAM kullanımını drastik şekilde düşüreceğini ve işlemci maliyetini azaltarak sistem hızını artıracağını öngörüyoruz.

### Ölçüm Sonuçları
| Metrik | Kopya | Pointer | Fark |
|---|---|---|---|
| malloc sayısı | 285001 | 35001 | 8.1x daha az |
| Bellek (MB) | 91.72 MB | 9.72 MB | 9.4x daha az |
| Süre (ms) | 15.04 ms | 3.27 ms | 4.6x daha hızlı |

### Yorum
Elde edilen sayısal verilere göre Pointer modeli kesin bir üstünlük sağlamıştır. Kopya modelinde her listeye eklenen şarkı için bellekte `sizeof(Sarki)` (yaklaşık 328 byte) kadar yepyeni bir alan ayrılmakta ve 285 bin kez `malloc` çağrısı yapılarak işlemci darboğaza sokulmaktadır. Pointer modelinde ise şarkının sadece adresi (8 byte) kopyalandığı için RAM kullanımında 9.4 kat, çalışma süresinde ise `malloc` yükünün azalması sayesinde 8.1 kat performans artışı elde edilmiştir.

## 2. Linked List vs Hash Map

### Benchmark Tablosu
| N sarki  | LinkedList  | HashMap     | Fark    |
|----------|-------------|-------------|---------|
|      100 |      0.071 ms |      0.010 ms |     6.9x |
|     1000 |      1.014 ms |      0.006 ms |   157.2x |
|    10000 |     11.329 ms |      0.057 ms |   197.1x |
|   100000 |    201.070 ms |      1.629 ms |   123.5x |

### Yorum
Veri seti büyüdükçe Hash Map algoritması kesin olarak kazanmaktadır. Linked List, aranan veriyi bulmak için tüm düğümleri sırayla gezmek zorunda olduğundan zaman karmaşıklığı O(N)'dir ve süre doğrusal olarak artar. Hash Map ise anahtar değeri matematiksel bir indeks numarasına (hash) çevirerek veriye doğrudan ulaştığı için ortalama zaman karmaşıklığı O(1)'dir. Yalnızca 50 şarkının altındaki çok küçük listelerde önbellek (CPU Cache) yerelliği devreye gireceği için basit diziler/listeler tercih edilebilir.

## 3. ref_sayisi Olmasaydı Ne Olurdu?

### Deney
1. Yeni bir şarkı (s) bellekten tahsis edilir ve iki farklı çalma listesine (l1, l2) eklenir.
2. `ref_sayisi` mekanizması devre dışı bırakılır.
3. Şarkı l1 listesinden çıkarılır ve çıkarıldığı anda işletim sistemine `free` edilir (silinir).
4. Hemen ardından l2 listesi üzerinden aynı şarkının başlığı okunmaya çalışılır.

### Valgrind Çıktısı
```text
=== SORU 3: Use-After-Free Simülasyonu ===
[+] Sarki l1 ve l2'ye eklendi.
[-] Sarki l1'den cikariliyor ve aninda FREE ediliyor...
[!] l2 listesinden ayni sarkiya erisilmeye calisiliyor:

==16420== Invalid read of size 1
==16420==    at 0x4855D66: strlen (vg_replace_strmem.c:506)
==16420==  Address 0x4a86484 is 4 bytes inside a block of size 328 free'd

Okunan Baslik: Hayalet Sarki

==16420== Invalid free() / delete / delete[] / realloc()
==16420==    at 0x484F8EF: free (vg_replace_malloc.c:989)

==16420== ERROR SUMMARY: 31 errors from 8 contexts

```

### Yorum

Bu durum "Use-After-Free" ve "Double Free" hatalarına yol açar. İade edilmiş bir belleği okumak veya yazmak uygulamanın çökmesine (Segmentation Fault) sebep olurken, siber güvenlik açıklarına (exploit) zemin hazırlar. Programın hata vermeden "Hayalet Sarki" başlığını okuyup bazen çalışıyor görünmesinin sebebi ise işletim sisteminin bellek yönetim (Memory Management) stratejisidir. Bellek `free` edildiğinde sistem veriyi anında silip üzerine sıfır yazmaz; o alanı "kullanılabilir" işaretler. Üzerine başka bir işlem yeni veri yazana kadar o adresteki eski veri (hayalet veri) okunmaya devam eder.

## 4. 10x Büyütme Analizi

### Hesaplama

500.000 -> 5.000.000 kullanıcı demek (Kullanıcı başı 20 liste ve 50 şarkı varsayımıyla):

* **Pointer Dizileri:** 5.000.000 kullanıcı × 20 liste × 50 şarkı × 8 byte = 40.000.000.000 byte (~40 GB RAM maliyeti)
* **Hash Map Overhead:** 10 milyon şarkılık bir pointer tablosu: 10.000.000 × 8 byte = ~80 MB RAM maliyeti
* **Kullanıcı Struct Ek Yükü:** 5.000.000 × 20 liste × 64 byte = ~6.4 GB ek bellek yükü.

### Mimari Değişiklik Önerileri

İlk darboğaz Dinamik Bellek (Heap) Tahsisi yapısı olurdu. İşletim sistemine milyonlarca kez yapılacak küçük boyutlu `malloc` ve `free` çağrıları, belleğin delik deşik olmasına (Memory Fragmentation) sebep olur ve sistem kilitlenir.

Şu mimari kararı değiştirirdim: Çalma listesi büyümleri için her seferinde `malloc` kullanmak yerine "Memory Pool" (Bellek Havuzu) mimarisine geçerdim. İşletim sisteminden program açılışında tek seferde 10 GB gibi büyük bir bellek bloğu tahsis eder, küçük nesne ve dizi atamalarını kendi iç sistemim (Slab Allocator) üzerinden işletim sistemini hiç yormadan yönetirdim. Ayrıca CPU Cache isabetini artırmak için struct elemanlarını yeniden sıralardım (Memory Alignment).
