# ISMus

**ISMus**, etrafındaki radyo dünyasını keşfetmek için açık kaynaklı, çok
radyolu bir el cihazıdır: sub-GHz kumandalar, NFC ve 125 kHz RFID kartlar,
kızılötesi ve 2.4 GHz cihazlar. Kendi yazılımı olan **EkoOS** ile çalışır.
Maskotu **Eko**, cihazın ne yaptığına tepki veren piksel art bir yarasadır.

Flipper Zero'dan ilham alınmıştır. Buradaki her şey bize ait ve tamamen
açıktır: şemalar, PCB, malzeme listesi, yazılım, kasa, çizimler ve dokümanlar.

> **Repo adı hakkında:** Bu reponun adı `ISMus-One`, ama **tüm ISMus ailesini**
> barındırır: hem **ISMus One** hem **ISMus Pro**.

[English README](README.md)

## Aile

| | ISMus One | ISMus Pro |
|---|---|---|
| Amaç | Fiyat/performans | Gelişmiş, daha çok radyo |
| Yapım | Pertinaks üzerine kablolama, sonra taşıyıcı PCB | Özel 2 katlı PCB |
| İşlemci + ekran | LilyGO T-Display S3 | LilyGO T-Display S3 |
| Sub-GHz | 1x CC1101 (433 MHz) | 2x CC1101 (433 + 868 MHz) |
| NFC 13.56 MHz | PN532 | PN532 |
| RFID 125 kHz | RDM6300 (okuma) | RDM6300 (okuma) |
| 2.4 GHz | 1x NRF24L01+ PA/LNA | 2x NRF24L01+ PA/LNA |
| Kızılötesi | Gönderme + alma | Gönderme + alma |
| LoRa | - | SX1262 |
| GPS | - | NEO-6M |
| Pil | ~1800 mAh LiPo | 3000 mAh LiPo + pil ölçer |
| Tahmini maliyet (TL, Aralık 2026) | ~3.800-4.300 | ~7.000-8.500 |

Tarihli maliyet dökümü için [docs/cost.md](docs/cost.md).

## Başlarken

1. [Pin şemasını](docs/pinout.md) ve [ISMus One yapım rehberini](docs/build-one.md) oku.
2. Parçaları [malzeme listesinden](hardware/bom/) sipariş et (sadece yerli satıcılar).
3. EkoOS'u derle ve yükle: [docs/flashing.md](docs/flashing.md).

## Yasal uyarı ve güvenlik

ISMus bir öğrenme ve araştırma aracıdır. **Sadece sana ait veya test etme
iznin olan cihazlarda** kullan. Radyo yayını BTK tarafından düzenlenir; herhangi
bir gönderme özelliğini kullanmadan önce [docs/legal.md](docs/legal.md),
cihazı yapmadan önce [docs/lipo-safety.md](docs/lipo-safety.md) dosyasını oku.

## Lisanslar

| Klasör | Lisans |
|---|---|
| `firmware/`, `tools/` | GPL-3.0-or-later |
| `hardware/`, `enclosure/` | CERN-OHL-S-2.0 |
| `assets/`, `docs/` | CC-BY-SA-4.0 |

Ayrıntılar için [LICENSE](LICENSE) ve [LICENSES/](LICENSES/).
