# Stabilizacja pojazdu jednośladowego: koło reakcyjne kontra żyroskop

🇬🇧 [English version](README.md)

Dwa małe, zdalnie sterowane, drukowane w 3D „motocykle”, które same utrzymują pion: jeden z **kołem
reakcyjnym**, drugi z **żyroskopem** (dwa przeciwbieżne koła zamachowe w przegubie obracanym serwem).
Mają wspólną platformę, elektronikę i oprogramowanie, więc obie metody da się porównać bezpośrednio.

To moja praca inżynierska z Politechniki Poznańskiej (2025). Publikuję ją **razem ze wszystkim, co poszło
nie tak**, żeby projekt dało się rozwijać, a nie tylko oglądać.

![Oba modele](docs/media/both-models.jpg)

| Model z kołem reakcyjnym | Model z żyroskopem |
|---|---|
| ![Model z kołem reakcyjnym](docs/media/reaction-wheel-model-side.jpg) | ![Model z żyroskopem](docs/media/gyro-model-side.jpg) |

## Wyniki w jednej tabeli

| | Koło reakcyjne | Żyroskop* |
|---|---|---|
| Maks. wychylenie statyczne, z którego wraca | 6° | 13° |
| Średnie wychylenie w jeździe | 1,2° | – |
| Czas powrotu do pionu | 300 ms | 450 ms |
| Średni pobór mocy | 0,9 W | 5 W |
| Samodzielne wstanie z pozycji leżącej | ❌ (~6°) | ❌ (~13°) |
| Masa | 845 g | 1290 g |

\*orientacyjnie: drgania kół zamachowych uniemożliwiły testy w ruchu.

**Największy błąd:** silnik Nidec koła reakcyjnego, przewidziany na 12 V, pracował z akumulatora 2S (7,4 V),
czyli na ok. 38% swojej mocy. Pełna lista razem z poprawkami jest we **[Wnioskach](docs/lessons-learned.pl.md)**.

## Zawartość repozytorium

| Katalog | Zawartość |
|---|---|
| [`firmware/`](firmware) | firmware ESP32 + FreeRTOS (PlatformIO), PID, MQTT, wykres telemetrii |
| [`hardware/`](hardware) | schematy połączeń KiCad (+ PDF), BOM, mapowanie pinów, rozpływ zasilania |
| [`mechanical/`](mechanical) | oryginały z Fusion 360, eksporty STEP/STL, skrypt eksportu |
| [`server/`](server) | Docker Compose: Mosquitto + Node-RED (+ opcjonalnie InfluxDB/Grafana) |
| [`thesis/`](thesis) | źródła LaTeX i **[PDF pracy](thesis/metody-stabilizacji-pojazdow-jednosladowych.pdf)** |
| [`docs/`](docs) | [wnioski](docs/lessons-learned.pl.md), [roadmapa](docs/roadmap.md), zdjęcia |

## Szybki start

```bash
# 1. stacja naziemna (broker MQTT + Node-RED)
cd server && docker compose up -d

# 2. firmware
cd ../firmware
cp src/Settings/secrets.example.h src/Settings/secrets.h    # Wi-Fi + IP brokera MQTT
pio run -e reaction_wheel -t upload                          # albo -e gyro
```

Wydrukuj części z `mechanical/stl` (PLA, 0,2 mm, wypełnienie 15–30%), połącz moduły według
`hardware/pdf`, a potem nastrój PID na żywo przez MQTT (zob. [firmware/README](firmware/README.md)).

## Jak to działa

- **Pomiar:** MPU6050 (DMP) podaje kąt przechyłu, a INA226 mierzy moc do porównania zużycia energii.
- **Koło reakcyjne:** PID na kącie przechyłu → moment z rozpędzania i hamowania koła na silniku Nidec 24H.
- **Żyroskop:** dwa koła zamachowe kręcą się z prędkością ~15 000 obr/min w przeciwnych kierunkach. PID
  przechyla przegub serwem, a precesja żyroskopowa daje moment stabilizujący. Przeciwbieżność znosi
  niepożądany efekt przy skręcaniu.
- **Sterowanie:** zadania FreeRTOS i kolejki na obu rdzeniach ESP32, telemetria i komendy przez MQTT, panel
  w Node-RED, opcjonalnie odbiornik RC FlySky i-BUS.

## Rozwój

Zgłoszenia i pull requesty są mile widziane, zwłaszcza punkty z [roadmapy](docs/roadmap.md): ponowne testy
na 3S, parametryczne koło reakcyjne we FreeCAD/build123d, wyważone koła zamachowe, lepsza filtracja.
Jeśli zbudujesz własny egzemplarz, podziel się zdjęciami i wynikami w zgłoszeniu.

## Licencja

| Część | Licencja |
|---|---|
| Firmware, skrypty, konfiguracja | [MIT](LICENSE) |
| Projekt sprzętu i mechaniki (KiCad, Fusion, STEP, STL) | [CERN-OHL-P-2.0](LICENSES/CERN-OHL-P-2.0.txt) |
| Tekst pracy, własne zdjęcia i ryciny, dokumentacja | [CC BY 4.0](LICENSES/CC-BY-4.0.txt) |

Materiały osób trzecich mają własne warunki; zob. [thesis/README](thesis/README.md#third-party-material).

Autor: Roman Nawrot · promotor: dr hab. inż. Konrad Urbański · Politechnika Poznańska, 2025
