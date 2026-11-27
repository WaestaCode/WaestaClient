<p align="center">
  <img src="https://img.shields.io/badge/WaestaClient-v1.0-blueviolet?style=for-the-badge&logo=gamepad&logoColor=white" alt="Version"/>
  <img src="https://img.shields.io/badge/DDNet-Cheat%20Client-ff6b6b?style=for-the-badge&logo=steam&logoColor=white" alt="DDNet"/>
  <img src="https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white" alt="Platform"/>
  <img src="https://img.shields.io/badge/Language-C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++"/>
  <img src="https://img.shields.io/badge/License-Open%20Source-success?style=for-the-badge&logo=opensourceinitiative&logoColor=white" alt="License"/>
</p>

<h1 align="center">
  🎮 WaestaClient
</h1>

<p align="center">
  <b>DDNet için gelişmiş cheat client — Aimbot, Hareket, Uçuş ve Görsel yardımcıları ile donatılmış.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Aimbot-✔-brightgreen?style=flat-square" alt="Aimbot"/>
  <img src="https://img.shields.io/badge/Movement-✔-brightgreen?style=flat-square" alt="Movement"/>
  <img src="https://img.shields.io/badge/Flight-✔-brightgreen?style=flat-square" alt="Flight"/>
  <img src="https://img.shields.io/badge/Visuals-✔-brightgreen?style=flat-square" alt="Visuals"/>
  <img src="https://img.shields.io/badge/Anti%20Detect-✔-brightgreen?style=flat-square" alt="Anti Detect"/>
</p>

---

## 📋 İçindekiler

- [🎯 Özellikler](#-özellikler)
- [🔫 Aimbot Sistemi](#-aimbot-sistemi)
- [🏃 Hareket Yardımcıları](#-hareket-yardımcıları)
- [🚀 Uçuş Yardımcıları](#-uçuş-yardımcıları)
- [👁️ Görsel Yardımcılar](#️-görsel-yardımcılar)
- [🛠️ Kurulum](#️-kurulum)
- [⚙️ Derleme](#️-derleme)
- [🤝 Katkıda Bulunma](#-katkıda-bulunma)

---

## 🎯 Özellikler

WaestaClient, DDNet oyun deneyiminizi bir üst seviyeye taşıyan **40'tan fazla özellik** sunar. Tüm özellikler varsayılan olarak **kapalıdır** — istediğiniz özellikleri ayarlar menüsünden aktif edin.

### 🏗️ Mimari

```
WaestaClient
├── 🔫 Aimbot         → Hedefleme, otomatik ateş, hook aimbot
├── 🏃 Hareket        → Buzdan kaçınma, denge, koruma sistemleri
├── 🚀 Uçuş           → Pilot, Hook/Fly Ride, Triple Fly
└── 👁️ Görsel          → ESP, menzil gösterici, tahmin yolu
```

---

## 🔫 Aimbot Sistemi

| Özellik | Açıklama | Modlar |
|---------|----------|--------|
| **Hook Aimbot** | Hook'u otomatik hedefe yönlendirir | Yakın / Düşük HP / Tahminli |
| **Weapon Aimbot** | Silahı hedefe yönlendirir | Yakın / Düşük HP / Tahminli |
| **Gizli Aim** | İmleciniz değişmez, sunucu tarafında hedefleme | — |
| **Otomatik Ateş** | Menzile girince otomatik ateş eder | — |
| **Otomatik Hook** | Menzile girince otomatik hook atar | — |
| **Auto Hammer** | Otomatik çekiç vurma | Yakın / Donmuş Öncelikli |
| **Hedef İşaretleyici** | Hedefe kırmızı çizgi + nişangah çizer | — |
| **Hedef Kutusu** | Hedefin etrafında turuncu kare | — |
| **FOV Gösterici** | Görüş açısı çizgileri | — |

<details>
<summary>💡 <b>Aimbot Modları Detay</b></summary>

- **Mod 0 — Yakın:** En yakın oyuncuyu hedefler
- **Mod 1 — Düşük HP:** En düşük HP'li oyuncuyu hedefler
- **Mod 2 — Tahminli:** Oyuncunun 3 tick sonraki pozisyonunu hesaplar

</details>

---

## 🏃 Hareket Yardımcıları

### Temel Hareket

| Özellik | Açıklama |
|---------|----------|
| **Otomatik Zıplama** | Yürürken otomatik zıplar (3 mod) |
| **Moonwalk** | Yön tuşuna basılıyken ileri-geri sallanma |
| **Otomatik Hook** | Düşerken en yakın yüzeye hook atar |
| **Otomatik Ateş** | Sürekli ateş |
| **Hızlı Durma** | Anında durma (yön / yön+hook modları) |

### 🛡️ Koruma Sistemleri

| Özellik | Açıklama |
|---------|----------|
| **Buzdan Kaçınma** | Freeze tile'ları algılar ve yön değiştirir |
| **Atılma Koruması** | Uçurumdan düşmeyi engeller |
| **Hook Asma** | Hook ile havada asılı kalma |
| **Hook Kaçış** | Freeze'e çekilirken hook'u bırakır |
| **Zıplama Kurtarma** | Freeze'e düşerken otomatik zıplar |
| **Freeze'de /kill** | Freeze olunca otomatik /kill |
| **Anti Fling** | Fırlatılmayı engeller (durdur / ters modlar) |
| **Jump Save** | Freeze/Death/İkisi algılayıp zıplar |
| **Hook Avoid** | Hook tehlikesini algılar (iptal / yönlendir) |
| **Freeze Kaçınma** | Gelişmiş freeze engelleme (ters / zıpla / hook) |
| **Greedy Avoid** | Agresif kaçınma modu |
| **Anti AFK** | AFK atılmayı engeller |

### 🎭 Gizli Özellikler

| Özellik | Açıklama |
|---------|----------|
| **Fake Aim** | Sahte nişan (spin / random / ters / yakın / sabit) |
| **Ghost Move** | Yön, hook ve zıplama gizleme |
| **Kenar Dengesi** | Platform kenarında denge (yön / hook / ikisi) |

---

## 🚀 Uçuş Yardımcıları

| Özellik | Açıklama | Modlar |
|---------|----------|--------|
| **Pilot** | İmlece doğru uçuş | Basit / Yumuşak / Agresif |
| **Hook Ride** | Hook ile sürüklenme | Yukarı / Yönlü |
| **Fly Ride** | Oyuncuya tutunarak uçma | Yakın / İmlece Doğru |
| **Triple Fly** | Üçlü uçuş sistemi | Otomatik / Manuel |
| **Hook Hover** | Havada asılı kalma | Tavan / En Yakın |
| **Laser Unfreeze** | Lazerle donmuş oyuncuyu çözme | Yakın / En Donmuş |
| **Laser Solve** | Lazer açısı çözücü | — |

---

## 👁️ Görsel Yardımcılar

### HUD & ESP

| Özellik | Açıklama |
|---------|----------|
| **Modül Paneli** | Aktif özellikleri gösteren HUD |
| **Kalan Zıplama** | Kalan zıplama hakkını gösterir |
| **Ekran Dışı Oklar** | Görünmeyen oyuncuları ok ile gösterir |
| **Trajectory ESP** | Tüm oyuncuların yolunu tahmin eder |

### Menzil Göstericileri

| Özellik | Açıklama |
|---------|----------|
| **Hook Menzil Çemberi** | Hook menzilini gösterir |
| **Hammer Vurma Alanı** | Çekiç menzilini gösterir |
| **Hammer FOV** | Çekiç görüş açısını gösterir |
| **Silah Nişan Çizgisi** | Silah yönünde çizgi |
| **Düşman Zıplama Sayısı** | Düşmanların kalan zıplamasını gösterir |

### Harita & Efektler

| Özellik | Açıklama |
|---------|----------|
| **Tile Outlines** | Freeze/Death tile çerçeveleri |
| **Tahmin Edilen Yol** | Kendi yolunuzu tahmin eder |
| **Rainbow Tee** | Gökkuşağı renk efekti |
| **Trail** | Arkada iz bırakma |

---

## 🛠️ Kurulum

### Hazır Build (Kolay Yol)

1. **Releases** sayfasından son sürümü indirin
2. Klasörü istediğiniz yere çıkartın
3. `DDNet.exe` dosyasını çalıştırın
4. Ayarlar → WaestaClient sekmesinden özellikleri açın

### ⚠️ Önemli Notlar

- Tüm özellikler varsayılan olarak **kapalıdır**
- Ayarlar `%APPDATA%\DDNet\settings_waesta.cfg` dosyasında saklanır
- `data/waestaclient/` klasörü exe ile aynı dizinde olmalıdır

---

## ⚙️ Derleme

### Gereksinimler

- **Windows 10/11**
- **Visual Studio 2022+** (C++ desteği ile)
- **CMake 3.20+**
- **Git**

### Adımlar

```powershell
# 1. Repoyu klonlayın
git clone https://github.com/WaestaCode/WaestaClient.git
cd WaestaClient

# 2. Build klasörü oluşturun
mkdir build
cd build

# 3. CMake ile yapılandırın
cmake .. -G "Visual Studio 17 2022" -A x64

# 4. Derleyin
cmake --build . --config Release --target game-client

# 5. Çalıştırın
.\Release\DDNet.exe
```

---

## 🎮 Kullanım

### Ayarlar Menüsü

WaestaClient ayarlarına erişmek için:

```
Ayarlar → WaestaClient (sidebar'dan)
```

4 ana sekme bulunur:

| Sekme | İçerik |
|-------|--------|
| 🔫 **Aimbot** | Hedefleme, otomatik ateş/hook, auto hammer |
| 🏃 **Hareket** | Zıplama, koruma, kaçınma, denge |
| 🚀 **Uçuş** | Pilot, hook/fly ride, triple fly, laser |
| 👁️ **Görsel** | ESP, menzil, tahmin, efektler |

### Hızlı Başlangıç

1. **Hareket Yardımcıları Aktif** → Açın
2. **Buzdan Kaçınma** → Açın (freeze tile'larından otomatik kaçınır)
3. **Hook Menzil Çemberi** → Açın (hook menzilini görsel olarak gösterir)
4. İstediğiniz diğer özellikleri açın

---

## 📂 Proje Yapısı

```
WaestaClient/
├── src/
│   ├── game/client/components/tclient/
│   │   ├── waesta.cpp          # Ana cheat motoru (~1800+ satır)
│   │   ├── waesta.h            # WaestaClient sınıf tanımı
│   │   ├── menus_waesta.cpp    # Ayarlar menü UI
│   │   └── menus_tclient.cpp   # WaestaClient sidebar
│   └── engine/shared/
│       └── config_variables_waesta.h  # Tüm config değişkenleri
├── data/waestaclient/          # Logo, font, dil dosyaları
├── build/                      # Derleme çıktıları
└── README.md
```

---

## 🔧 Config Değişkenleri

Tüm config değişkenleri `wc_` prefix'i ile başlar. Konsola yazarak da değiştirilebilir:

```
wc_aimbot_enabled 1
wc_movement_enabled 1
wc_ice_avoid 1
wc_aimbot_fov 180
```

<details>
<summary>📋 <b>Tüm Config Değişkenleri Listesi</b></summary>

#### Aimbot
| Değişken | Varsayılan | Aralık | Açıklama |
|----------|-----------|--------|----------|
| `wc_aimbot_enabled` | 0 | 0-1 | Ana aimbot toggle |
| `wc_aimbot_hook` | 0 | 0-1 | Hook aimbot |
| `wc_aimbot_weapon` | 0 | 0-1 | Silah aimbot |
| `wc_aimbot_mode` | 0 | 0-2 | Mod seçimi |
| `wc_aimbot_fov` | 90 | 1-360 | Görüş açısı |
| `wc_aimbot_range` | 800 | 100-10000 | Menzil |

#### Hareket
| Değişken | Varsayılan | Açıklama |
|----------|-----------|----------|
| `wc_movement_enabled` | 0 | Ana hareket toggle |
| `wc_ice_avoid` | 0 | Buzdan kaçınma |
| `wc_fast_stop` | 0 | Hızlı durma |
| `wc_balance` | 0 | Kenar dengesi |
| `wc_hook_avoid` | 0 | Hook tehlike engelleme |

#### Uçuş
| Değişken | Varsayılan | Açıklama |
|----------|-----------|----------|
| `wc_flight_enabled` | 0 | Ana uçuş toggle |
| `wc_pilot` | 0 | Pilot modu |
| `wc_hook_ride` | 0 | Hook ride |
| `wc_fly_ride` | 0 | Fly ride |
| `wc_triple_fly` | 0 | Triple fly |

</details>

---

## 🤝 Katkıda Bulunma

Katkılarınızı bekliyoruz! Yeni özellik eklemek veya bug düzeltmek için:

1. Bu repoyu **fork** edin
2. Yeni bir **branch** oluşturun (`git checkout -b yeni-ozellik`)
3. Değişikliklerinizi **commit** edin (`git commit -m 'Yeni özellik eklendi'`)
4. Branch'inizi **push** edin (`git push origin yeni-ozellik`)
5. Bir **Pull Request** açın

---

## ⚠️ Sorumluluk Reddi

Bu proje eğitim amaçlıdır. Kullanımdan doğan sonuçlardan kullanıcı sorumludur. Hile kullanımı sunucu kurallarını ihlal edebilir ve ban ile sonuçlanabilir.

---

<p align="center">
  <b>WaestaClient</b> ile DDNet deneyiminizi bir üst seviyeye taşıyın! 🚀
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Made%20with-❤️-red?style=for-the-badge" alt="Made with love"/>
  <img src="https://img.shields.io/badge/By-WaestaCode-blueviolet?style=for-the-badge" alt="WaestaCode"/>
</p>
