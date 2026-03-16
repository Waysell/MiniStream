# MINISTREAM

## Soru 1 — Neden pointer modeli?

Sistem mimarisinde veri tekrarını önlemenin donanımsal etkilerini ölçmek için Kopya Modeli ve Pointer Modeli karşılaştırılmıştır. Yapılan deneyde 10.000 benzersiz şarkı (havuz) ve 50'şer şarkı içeren 5.000 adet çalma listesi oluşturulmuştur.

**İstenen Karşılaştırma:**
Kopya modeli 82 MB harcadı, pointer modeli 2 MB harcadı. Fark yaklaşık 41x.

Bu devasa fark şöyle hesaplanır: Kopya modelinde her listeye eklenen şarkı için bellekte `sizeof(Sarki)` (328 byte) kadar yepyeni bir alan ayrılır. Hesaplaması şöyledir:
* **Havuz:** 10.000 şarkı × 328 byte = 3.280.000 byte (~3.28 MB)

* **Kopyalar:** 5.000 liste × 50 şarkı × 328 byte = 82.000.000 byte (~82 MB)

* **Referanslar:** 5.000 liste × 50 şarkı × 8 byte (pointer) = 2.000.000 byte (~2 MB).



---

## Soru 2 — Linked list mi, hash map mi?

Veritabanı arama algoritmalarının sistem hızına etkisini ölçmek için aynı veri setleri üzerinde 1.000 adet arama sorgusu çalıştırılmış ve elde edilen benchmark tablosu aşağıda sunulmuştur:

| Şarkı Sayısı (N) | Linked List Süresi | Hash Map Süresi | Performans Farkı |
| :--- | :--- | :--- | :--- |
|      100 |      0.181 ms |      0.026 ms |     6.9x |
|     1000 |      3.453 ms |      0.023 ms |   152.6x |
|    10000 |     13.252 ms |      0.047 ms |   281.8x |
|   100000 |    329.808 ms |      1.723 ms |   191.5x |

100 şarkıda fark 6.9x, 100.000 şarkıda fark 191.5x.

Bu farkın nedeni şudur: Linked List yapısı arama yaparken tüm elemanları sırayla gezmek zorundadır, bu nedenle zaman karmaşıklığı O(n)'dir. Veri sayısı arttıkça süre doğrusal olarak uzar. Hash Map ise matematiksel bir özetleme (hash) fonksiyonu kullanarak hedef verinin bellek adresini doğrudan hesaplar. Karmaşıklığı ortalama O(1)'dir ve veri sayısı artsa da hızdan ödün vermez. 

50 şarkının altında Linked List tercih edilebilir çünkü bu kadar küçük verilerde bilgisayarın önbellek (CPU Cache) yerelliği devreye girer. Diziler bellekte ardışık durduğu için önbelleğe çok hızlı yüklenir. Hash Map'in hash hesaplama ve kova (bucket) atlama maliyeti, çok küçük listelerde doğrusal aramanın basitliğinden daha yavaş kalabilir.

---

## Soru 3 — ref_sayisi olmasaydı ne olurdu?

`ref_sayisi` (Referans Sayacı) kontrolü kaldırılıp bir şarkı aynı anda iki farklı listeye eklendiğinde, bellek sahipliği (ownership) mekanizması çöker. Eğer bu şarkı listelerden birinden çıkarılıp anında `free` edilirse, diğer liste artık RAM'de tahsis edilmemiş (ölü) bir bellek alanına işaret etmeye devam eder (Dangling Pointer).

Bu senaryo `test_ref_sayisi_olmasa.c` dosyasıyla simüle edilmiş ve Valgrind'den bizzat şu çıktılar elde edilmiştir:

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
==16420==    by 0x4001C96: liste_temizle (ministream.c:74)

==16420== ERROR SUMMARY: 31 errors from 8 contexts

```

**Bu hata neden tehlikelidir?**
Çıktıdaki `Invalid read` (Use-After-Free) ve `Invalid free()` (Double Free) hataları sistem güvenliği ve stabilitesi için ölümcüldür. RAM'de işletim sistemine iade edilmiş bir adrese yazma veya okuma yapmak uygulamanın öngörülemez şekillerde aniden çökmesine (Segmentation Fault) sebep olur. Siber güvenlikte saldırganlar bu açığı (Use-After-Free) kullanarak boşaltılmış bellek bloklarına zararlı kodlar (exploit) enjekte edip sistemin kontrolünü ele geçirebilirler.

**Neden bazen "çalışıyor" görünür?**
Valgrind çıktısındaki `Okunan Baslik: Hayalet Sarki` satırı bu durumun en büyük teknik kanıtıdır. Şarkı bellekten silinmesine ve Valgrind'in 31 farklı hata fırlatmasına rağmen, `printf` fonksiyonu o adresteki veriyi başarıyla okuyup ekrana yazdırabilmiştir. Bunun sebebi işletim sisteminin bellek yönetimi (Memory Management) stratejisidir. Bir alan `free` edildiğinde, işletim sistemi o veriyi fiziksel olarak anında silmez (üzerine sıfır yazmaz), sadece o bloğu "kullanılabilir" olarak işaretler. Eğer o adrese henüz başka bir işlem tarafından yeni bir veri yazılmamışsa, program "hayalet veriyi" okuyarak sanki hiçbir sorun yokmuş gibi çalışmaya devam eder. Ancak sistem yoğunlaştığında ve o adres üzerine başka bir veri yazıldığında rastgele zamanlarda açıklanamayan çökmeler başlar.

## Soru 4 — Bu sistemi 10x büyütsek ne değişirdi?

Hesap:
"500.000 -> 5.000.000 kullanıcı demek:"
(Not: Her kullanıcının 20 çalma listesi ve her listede ortalama 50 şarkı olduğu varsayılmıştır. 64-bit sistemlerde 1 pointer = 8 byte'tır.)

* **Pointer dizileri:** 5.000.000 kullanıcı × 20 liste × 50 şarkı × 8 byte = 40.000.000.000 byte (Yaklaşık **40 GB**)
* **Hash map overhead:** 10.000.000 şarkılık genişletilmiş bir kova (bucket pointer array) yapısı: 10.000.000 × 8 byte = 80.000.000 byte (Yaklaşık **80 MB** / 0.08 GB)

**İlk darboğaz Heap Yönetimi (Dinamik Bellek Dağıtımı) yapısı olurdu çünkü...** Milyonlarca kullanıcının sürekli liste oluşturup şarkı eklemesi ve çıkarması, işletim sistemine milyarlarca küçük boyutlu `malloc` ve `free` çağrısı gönderir. Bu durum RAM'in İsviçre peyniri gibi delik deşik olmasına (Memory Fragmentation - Bellek Parçalanması) yol açar. Bir süre sonra sistemde yeterli "toplam" boş alan olsa bile, ardışık (contiguous) bir alan bulunamayacağı için bellek tahsisi başarısız olur ve sistem çöker.

**Şu mimari kararı değiştirirdim:** Her çalma listesi genişlediğinde standart `malloc/realloc` kullanmak yerine, **"Memory Pool" (Bellek Havuzu)** mimarisine geçerdim. İşletim sisteminden program başlarken tek seferde devasa bir bellek bloğu (örneğin 10 GB) tahsis eder, liste büyümelerini kendi iç algoritmamla (Slab Allocator) işletim sistemini hiç yormadan yönetirdim.

---
**Ek Soru: Kullanıcı struct'ını sisteme eklediğinizi düşünün.**

Bizim sistemimizdeki `CalmaListesi` struct yapımız (id, isim dizisi, kapasite, eleman_sayısı, pointer) RAM'de bellek hizalaması (memory alignment) ile birlikte yaklaşık **64 byte** yer kaplamaktadır.

5.000.000 kullanıcı × 20 liste × 64 byte (sizeof(CalmaListesi)) = 6.400.000.000 byte (**Yaklaşık 6.4 GB**)

**Bu ek bellek yükü sistemi nasıl etkilerdi?**
Sadece fiziksel kapasiteyi doldurmakla kalmaz, sistem hızını doğrudan baltalardı. Bu kadar fazla struct'ın belleğe dağınık şekilde dağılması, **CPU Cache Miss** (İşlemci Önbellek Iskalaması) oranlarını tavan yaptırır. İşlemci, aradığı veriyi L1/L2 önbelleğinde bulamadığı için sürekli yavaş olan ana RAM'e gitmek zorunda kalır. Ayrıca bellek doluluk oranı %90'ları geçtiğinde işletim sistemi verileri RAM'den Diske kaydırmaya başlar (Paging/Swap işlemi) ve sistem saniyelerce yanıt veremez hale gelir (Thrashing).