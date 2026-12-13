# Wnioski: co poszło nie tak

🇬🇧 [English version](lessons-learned.md)

Praca została obroniona, ale żaden z modeli nie wstał samodzielnie, a model żyroskopowy nie przeszedł testów
w ruchu. Z perspektywy czasu większość przyczyn to moje błędy projektowe, a nie fizyczne ograniczenia metod.
Spisuję je otwarcie, żeby nikt nie musiał ich powtarzać. To jednocześnie [roadmapa](roadmap.md) projektu.

## 1. Silnik koła reakcyjnego był „głodzony”: 7,4 V zamiast 12 V

Nidec 24H to silnik na **12 V**. Cały pojazd zasilałem z akumulatora **LiPo 2S (7,4 V nominalnie)**.
W silniku BLDC prędkość bez obciążenia i moment rozruchowy rosną w przybliżeniu proporcjonalnie do napięcia,
a dostępna moc z jego kwadratem:

| Wielkość | Zależność | 7,4 V względem 12 V |
|---|---|---|
| Prędkość bez obciążenia | U | ≈ 62% (≈ 3600 zamiast ≈ 5900 obr/min) |
| Moment rozruchowy | U | ≈ 62% |
| Maksymalna moc mechaniczna | U² | ≈ 38% |
| Energia zgromadzona w kole, ½·I·ω² (to ona podnosi pojazd przy hamowaniu koła) | ω² | ≈ 38% |

Pod obciążeniem napięcie pakietu 2S spada jeszcze bardziej. W pracy (rozdział 5) napisałem, że ograniczeniem
była **„zbyt mała moc zastosowanego silnika”**. To nieprawda: silnik był w porządku, tylko dostawał za mało
napięcia. Próba samodzielnego wstania dała tylko ~6°.

**Poprawka:** LiPo 3S (11,1 V nominalnie). Regulatory ESC (2–3S), silniki A2212 i przetwornica MP1584 to
przyjmą, **ale** najpierw punkt 2. Trzeba też sprawdzić maksymalne napięcie swojej wersji Nideca
(naładowany pakiet 3S ma 12,6 V). *Status: hipoteza, jeszcze nie przetestowana.*

## 2. Serwa wisiały na szynie akumulatora

Według schematu serwa MG995 są zasilane prosto z akumulatora (za bocznikiem INA226), a nie z przetwornicy 5 V.
MG995 ma zakres **4,8–7,2 V**, a naładowany pakiet 2S daje **8,4 V**. Przeżyły, ale cały czas pracowały poza
specyfikacją. Na 3S by się spaliły.

**Poprawka:** osobny BEC 5–6 V dla serw.

## 3. Niewyważone koła zamachowe położyły model żyroskopowy

Dwa stalowe koła zamachowe (Ø50 mm, 120 g, do ~15 000 obr/min na silnikach A2212) były montowane ręcznie
i **przyklejone silikonem**. Niewyważenie dawało silne drgania, które zalewały odczyty MPU6050. Leczyłem
objawy: pianka, silikon i miękkie podkładki pod czujnikiem, średnia ruchoma, filtr komplementarny, filtry
dolnoprzepustowe. Nic naprawdę nie pomogło, bo źródło zakłóceń było mechaniczne. W efekcie model
żyroskopowy przetestowałem tylko statycznie.

**Poprawka:** wyważone koła ze sztywnym, współosiowym mocowaniem na wale, wyważane razem z wirnikiem.
Dopiero potem mocowanie IMU i wbudowany cyfrowy filtr dolnoprzepustowy MPU6050, z nastawami dobranymi
na podstawie zmierzonego widma drgań, a nie metodą prób i błędów.

## 4. Za mały moment bezwładności koła reakcyjnego

Koło reakcyjne to wydrukowany dysk z PLA, dociążony **12 śrubami i nakrętkami M4**. Rozwiązanie tanie i łatwe
do strojenia, ale moment bezwładności (a więc energia, którą koło może zgromadzić) pozostaje mały.
Razem z punktem 1 to dlatego próba wstania dała tylko ~6°.

**Poprawka:** cięższy wieniec na większym promieniu (pierścień stalowy lub mosiężny albo więcej masy na
obwodzie), czyli masa jak najdalej od osi, na ile pozwala rama.

## 5. Wolne serwo w przegubie żyroskopu

Wstawanie z użyciem żyroskopu wymaga jak najszybszego obrócenia wirujących kół z +90° do −90°. MG995
(0,15 s/60°, ~11 kg·cm) to serwo do skrętu, nie szybki napęd. Model żyroskopowy osiągnął ~13°, więcej niż
koło reakcyjne, ale wciąż daleko od pionu.

**Poprawka:** szybsze i mocniejsze serwo cyfrowe albo motoreduktor z enkoderem.

## 6. Errata do tekstu pracy

- W punkcie 3.8 piszę, że obwody mocy i logiki są **odseparowane galwanicznie**. Nie są: MP1584 to
  przetwornica nieizolowana i wszystko ma wspólną masę.
- Część wartości w tabeli wyników (rozdział 4) dla modelu żyroskopowego jest orientacyjna, bo testów
  w ruchu nie udało się przeprowadzić (praca to zaznacza, ale warto powtórzyć).

## 7. Zaszłości w oprogramowaniu (poprawione w tym repozytorium)

- Dane do Wi-Fi i MQTT były wpisane na stałe w `utils.h`. Teraz są w `secrets.h`, który nie trafia do gita.
- Typ pojazdu przełączało się przez zakomentowanie `#define`. Teraz są dwa środowiska PlatformIO: `gyro`
  i `reaction_wheel`.
- Testy jednostkowe w `firmware/test` pochodzą z wcześniejszego projektu i nie są budowane (roadmapa).

## Co zadziałało

- **Koło reakcyjne** stabilizowało pojazd w miejscu oraz podczas jazdy prosto i po łuku: ≈ 300 ms powrotu
  do pionu po szturchnięciu, ≈ 1,2° średniego wychylenia w jeździe, ≈ 0,9 W średniego poboru mocy.
- Zadania FreeRTOS, kolejki i strojenie PID na żywo przez MQTT pozwalały szybko stroić regulator
  na prawdziwym modelu.
- Wspólna, drukowana platforma dla obu stabilizatorów pozwoliła uczciwie porównać obie metody.
