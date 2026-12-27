# Donanım Tasarımı (KiCad)

Bu klasör, özel uçuş kontrol kartının (Flight Controller) KiCad ile geliştirilen şematik, PCB ve donanım proje dosyalarını içerir.

## Teknik Mimari ve Tasarım Kriterleri
- **Ana Mikrodenetleyici:** STM32F427VIT
- **Tasarım Aracı:** KiCad (`.kicad_pro`, `.kicad_sch`, `.kicad_pcb`)
- **Güç ve Lojik Seviyesi:** Kart, **5V giriş** voltajını yalnızca **3.3V** seviyesine regüle eder. Bu sayede **NVIDIA Jetson Nano** GPIO pinleri (3.3V lojik) ile ek seviye dönüştürücüye ihtiyaç duymadan doğrudan uyumludur.
- **PCB Katman Yapısı ve Empedans:** Sinyal bütünlüğü, düşük gürültü ve kararlı referans düzlemleri için **4 katmanlı PCB** mimarisi ve iz empedansı kriterleri gözetilerek tasarlanmıştır.
- **PDN (Güç Dağıtım Ağı) Stratejisi:** Yüksek frekanslı anahtarlama gürültülerini bastırmak amacıyla dekuplaj kapasitörleri mikrodenetleyici besleme pinlerine en yakın konumda yerleştirilmiştir.
- **Programlama Arayüzü:** SWD / JTAG pinleri üzerinden programlama ve hata ayıklama desteği sunar.

## Dosya İçeriği
- `*.kicad_pro` — KiCad proje dosyası
- `*.kicad_sch` — Şematik tasarım dosyası
- `*.kicad_pcb` — 4 katmanlı PCB yerleşim dosyası

> **Montaj Notu:** Fiziksel üretim aşamasında tedarik nedeniyle yapılan USB konnektör değişikliği ve gerçek kart görselleri için [`docs/README.md`](../docs/README.md) dosyasına göz atabilirsiniz.
