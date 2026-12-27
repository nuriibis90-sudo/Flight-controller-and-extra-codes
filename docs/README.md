# Dokümantasyon ve Görseller

Bu klasör; şematik PDF çıktılarını, PCB 2D/3D önizlemelerini ve dizgisi tamamlanmış uçuş kontrol kartının gerçek fotoğraflarını içerir.

## Fiziksel Montaj Notu: USB Konnektör Değişikliği
Orijinal KiCad tasarımında yer alan USB konnektörü Türkiye'de tedarik edilemediği için, fiziksel montaj aşamasında yerine **4 pinli yedek bir USB Type-C konnektörü** takılmıştır.

- **Kablo ve Veri Aktarımı Kısıtı:** Kullanılan 4 pinli bağlantı yapısı (VBUS, D-, D+, GND) nedeniyle kart, çift ucu Type-C olan (`Type-C → Type-C`) kablolarla veri aktarımı **yapmamaktadır**.
- **Doğru Bağlantı:** Bilgisayar ile veri aktarımı ve bağlantı yalnızca **bir ucu USB-A, diğer ucu USB Type-C olan (`USB-A → USB-C`)** kablo kullanılarak gerçekleştirilmektedir.

## Klasör İçeriği
- Şematik tasarım dosyası (`.pdf`)
- PCB 2D / 3D render görselleri
- Kartın gerçek montaj fotoğrafları
