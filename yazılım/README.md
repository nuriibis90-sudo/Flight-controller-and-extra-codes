# Yazılım (Firmware)

Bu klasör, uçuş kontrol kartına ait temel donanım doğrulama kodlarını ve takım çalışmasından bağımsız olarak geliştirilen bireysel gömülü sistem çalışmalarını içerir.

## 1. Uçuş Kontrol Kartı Test Yazılımı (`STM32F427VIT`)
Kartın temel donanım işlevlerini doğrulamak amacıyla **STM32F427VIT** mikrodenetleyicisi için geliştirilen test kodlarını kapsar.

| Özellik / Test | Durum | Açıklama |
| --- | --- | --- |
| **ArduPilot Entegrasyonu** | Entegre Edilemedi | Mevcut sürümde karta ArduPilot entegrasyonu tamamlanamadı. |
| **PWM Sinyali Üretimi** | Çalışıyor | Çıkış pinlerinden PWM sinyali üretimi doğrulandı. |
| **LED Kontrolü** | Çalışıyor | Kart üzerindeki LED yakma ve kontrol testi başarılı. |
| **Gecikme (`delay`) Fonksiyonu** | Çalışmıyor | `delay` fonksiyonu gerçekleşmediği için gecikme işlemlerinde geçici olarak `for` döngüsü kullanıldı. |

## 2. Ekstra Çalışmalar (`STM32F411RE`)
Bu bölüm, uçuş kontrol kartı takım çalışmasından bağımsız olarak **STM32F411RE** mikrodenetleyicisi üzerinde geliştirilen bireysel ders ve pratik uygulamalarını içerir.

## Derleme ve Kullanım
- Projeler **STM32CubeIDE** üzerinden doğrudan içe aktarılıp (*Import → Existing Projects into Workspace*) derlenebilecek şekilde (`Core/`, `Drivers/`, `.ioc`, `.ld`, `.project`, `.cproject`) paylaşılmıştır.
- Derleme çıktıları (`Debug/`, `Release/`) depo boyutunu temiz tutmak adına hariç tutulmuştur.
