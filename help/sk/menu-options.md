# Možnosti

Ponuka **Možnosti** obsahuje nastavenia a konfiguráciu rozhrania.

- **Nastavenia…** (`Ctrl+P`) — hlavné okno nastavení: Všeobecné, Rozhranie,
  Titulky, Klávesnica a myš, Zoznam skladieb, Jednotky, TV, Typy súborov,
  Aktualizácie, Sieť a Pokročilé. Zmeny sa použijú ihneď; **Zrušiť** ich vráti späť.
  - **Všeobecné ▸ Video** nastavuje predvolený režim **Odstrániť
    prekladanie** (Žiadne / Yadif / Bwdif / Automatické) pre novo otvorené
    súbory — zmeňte ho pre jednotlivý súbor cez *Video ▸ Odstrániť
    prekladanie* (len Žiadne/Yadif/Bwdif; režim Automatické tam nie je
    ponúkaný, pretože má zmysel len ako predvolená hodnota). Režim
    **Automatické** používa Bwdif, ale len na snímkoch, ktoré súbor sám
    označuje ako prekladané, a progresívne snímky ponecháva bez zmeny.
  - **Všeobecné ▸ Preferovaný zvuk a titulky** nastavuje jazyky, medzi
    ktorými Vivace automaticky vyberá vstavané stopy súboru. **Predvolene
    zobrazovať titulky** automaticky zapne titulky, ak sú k dispozícii;
    jeho podvoľba **...ale nie ak je zvuk už v preferovanom jazyku**
    preskočí tieto automatické titulky, ak sa ich jazyk zhoduje so
    skutočne vybranou zvukovou stopou — užitočné, ak zvuku už rozumiete a
    nechcete, aby titulky v rovnakom jazyku odvádzali pozornosť.
    Ak má súbor bitmapovú a textovú stopu titulkov v rovnakom jazyku,
    napríklad MP4 vytvorené z televízneho záznamu, Vivace vyberie
    bitmapovú stopu. Bitmapová stopa zachováva polohu a farbu titulkov.
  - **Sieť** obsahuje karty OpenSubtitles, YouTube, Proxy a Prenos; **Proxy**
    nastavuje voliteľnú HTTP alebo SOCKS5 proxy platnú pre celú aplikáciu
    (vyhľadávanie OpenSubtitles, kontrolu aktualizácií a — iba pri HTTP —
    prehrávanie a yt-dlp); **Prenos** určuje pevný port, na ktorom počúva
    *Prehrávanie ▸ Prenášať do ▸ Smartfón/tablet*. Heslo účtu OpenSubtitles
    a heslo proxy sú teraz bezpečne uložené v správcovi poverení operačného
    systému, nie vo vlastných nastaveniach Vivace.
- **Zobraziť ikonu v oblasti oznámení** — udržať Vivace dostupné z oblasti oznámení.
- **Panely nástrojov**
  - **Panel nástrojov** / **Ovládací panel** — zobraziť alebo skryť každý panel.
  - **Upraviť hlavný panel nástrojov…** / **Upraviť ovládací panel…** — vybrať,
    ktoré tlačidlá sa zobrazia, ich poradie a veľkosť ikon.
- **Stavový riadok**
  - **Zobraziť stavový riadok** a čo zobrazuje: **Informácie o videu**,
    **Informácie o zvuku**, **Informácie o formáte**, **Informácie o dátovom
    toku**, **Počítadlo snímok**, **Zobraziť celkový čas**, **Zobraziť zostávajúci
    čas** a **Zobraziť aktuálny čas s milisekundami**.

**Tip:** celkové rozloženie (Basic / Mini / MPC) sa volí v *Nastavenia ▸ Rozhranie*.

## Inštalácia a aktualizácia yt-dlp

*Nastavenia ▸ Sieť ▸ YouTube* obsahuje začiarkavacie políčko **Používať
spravovaný yt-dlp**, ktoré určuje, ako Vivace získava a udržiava program
`yt-dlp`, ktorý používa na prehrávanie odkazov YouTube:

- **Zapnuté** (predvolené) — Vivace vám dokáže `yt-dlp` nainštalovať a
  udržiavať ho aktuálny. Pole **Cesta k yt-dlp:** je pevne nastavené na
  vlastnú kópiu Vivace a nedá sa upravovať priamo; kedykoľvek chcete
  stiahnuť najnovšie oficiálne vydanie, použite tlačidlo **Nainštalovať /
  aktualizovať yt-dlp…** (vedľa začiarkavacieho políčka). Sprístupní sa aj
  nastavenie **Automaticky aktualizovať yt-dlp:**, ktoré necháva Vivace
  vykonávať túto aktualizáciu samostatne — **Nikdy**, **Pri každom
  spustení yt-dlp**, alebo **Raz denne** či **Raz týždenne**. Automatická
  aktualizácia prebieha tesne predtým, než sa adresa URL z YouTube
  skutočne rozpozná alebo stiahne, takže prvé prehratie po tom, čo je na
  rade, trvá o niečo dlhšie; ak samotná aktualizácia zlyhá (napríklad pri
  výpadku siete), Vivace ticho pokračuje s už nainštalovanou verziou
  namiesto toho, aby prehrávanie zablokovala.
- **Vypnuté** — pre yt-dlp, ktorý si spravujete sami (napríklad
  nainštalovaný cez `pip` alebo správcu balíkov vášho operačného systému).
  Pole **Cesta k yt-dlp:** sa stane upraviteľným, takže ho môžete
  nasmerovať na túto kópiu, a **Automaticky aktualizovať yt-dlp** je
  zablokované — Vivace nikdy neinštaluje ani neaktualizuje yt-dlp, ktorý
  nespravuje. V tomto režime je zablokované aj tlačidlo **Nainštalovať /
  aktualizovať yt-dlp…**.

## Inštalácia poskytovateľa tokenov PO pre YouTube

Novšie videá na YouTube čoraz častejšie vyžadujú **token PO
(proof-of-origin)** len na to, aby sa vôbec prehrali — ide o všeobecnú
požiadavku na prehrateľnosť, nezávislú od cookies alebo prihlásenia. Bez
neho yt-dlp nahlási, že video nie je dostupné, aj pri bežnej, anonymnej
požiadavke. Platí to pre **oba** režimy — Streamovanie aj Stiahnuť a
prehrať — na rozdiel od cookies (iba pri sťahovaní, pozri nižšie) alebo
Deno (týka sa najmä režimu Stiahnuť a prehrať, pozri ďalej).

*Nastavenia ▸ Sieť ▸ YouTube* obsahuje tlačidlo **Nainštalovať
poskytovateľa tokenov PO…**, ktoré nastaví komunitný projekt
**„BgUtils POT Provider“**: malý plugin pre yt-dlp plus skript —
spúšťaný na vyžiadanie cez Deno, ten istý program opísaný ďalej —
vďaka ktorému môže yt-dlp automaticky vygenerovať token. Kliknite naň,
počkajte na dokončenie krátkeho procesu stiahnutia a zostavenia a je
hotovo; po nainštalovaní sa popisok tlačidla zmení na **Preinštalovať /
aktualizovať poskytovateľa tokenov PO…** pre prípad, že by neskôr bola
potrebná aktualizácia.

**Majte na pamäti:**

- Vyžaduje to funkčnú inštaláciu Deno (pozri „Inštalácia Deno pre
  sťahovanie z YouTube“ nižšie) — tlačidlo stiahne a zostaví vlastný
  skript poskytovateľa, ktorý yt-dlp následne spúšťa cez Deno vždy, keď
  video skutočne potrebuje token.
- Nie každé video potrebuje token PO, takže prehrávanie môže fungovať
  bez problémov aj bez tejto inštalácie — ale ak sa video hlási ako
  nedostupné, hoci inde sa prehráva bez problémov, oplatí sa ho
  nainštalovať.
- **Na Androide** je táto súčasť dodávaná spolu s Vivace a nastavuje sa
  automaticky — nie je čo inštalovať a neexistuje pre ňu žiadne
  podobné tlačidlo; jednoducho funguje.

## Cookies pre sťahovanie z YouTube

Režimy YouTube **Stiahnuť a prehrať** a **externý nástroj** sa môžu
správať, akoby ste boli prihlásení — to je potrebné pre videá s vekovým
obmedzením, dostupné iba členom alebo inak viazané na účet, a práve to
odomyká plnohodnotné sťahovanie v HD/4K. Vivace podporuje tri spôsoby
poskytnutia cookies (všetky v *Nastavenia ▸ Sieť ▸ YouTube*): **Získať
cookies z prehliadača** v systémoch Windows/Linux/macOS, **Prihlásiť sa
do YouTube…** na Androide a manuálny export súboru `cookies.txt` ako
záložná možnosť všade.

### Získať cookies z prehliadača (odporúčané v systémoch Windows/Linux/macOS)

Rozbaľovací zoznam **Získať cookies z prehliadača:** ponúka Firefox,
Chrome, Edge, Brave, Chromium, Operu, Safari, Vivaldi a Whale. Vyberte
svoj prehliadač a Vivace bude jeho cookies čítať priamo, vždy nanovo —
nie je čo exportovať a nič nezastaráva.

**Majte na pamäti:**

- YouTube výrazne skrátil platnosť vlastných cookies, takže predtým
  exportovaný súbor `cookies.txt` (pozri nižšie) môže zastarať v
  priebehu niekoľkých dní — táto možnosť tomu úplne zabráni tým, že
  číta priamo aktuálne úložisko cookies samotného prehliadača.
- **V systéme Windows tu skutočne funguje iba Firefox.** Chrome, Edge a
  ďalšie prehliadače založené na Chromiu v systéme Windows šifrujú
  svoje cookies spôsobom viazaným na samotný binárny súbor prehliadača
  („App-Bound Encryption“, Chrome 127+) — to úplne bráni nástroju
  yt-dlp, aj akémukoľvek inému externému nástroju, ich čítať. Ide o
  obmedzenie na strane Chromu, ktoré vývojári samotného yt-dlp
  nedokážu obísť. Verzie Chrome/Edge pre Linux a macOS nie sú ovplyvnené
  a fungujú normálne.
- Výber prehliadača tu má prednosť pred poľom **Súbor cookies:**
  nižšie, ak sú nastavené obe možnosti.
- **Vôbec nefunguje na Androide a nefunguje ani pre Chrome/Edge v
  systéme Windows** — v oboch prípadoch použite **Prihlásiť sa do
  YouTube** nižšie.

### Prihlásiť sa do YouTube (Android a záložné riešenie pre Chrome/Edge v systéme Windows)

*Nastavenia ▸ Sieť ▸ YouTube* obsahuje tlačidlo **Prihlásiť sa do
YouTube…** (vedľa poľa so súborom cookies), ktoré otvorí skutočnú
prihlasovaciu stránku priamo vo Vivace — na Androide ide o vstavaný,
natívny prvok WebView, v systémoch Windows/Linux/macOS o priložené
zobrazenie založené na Chromiu (QtWebEngine). Prihláste sa pod účtom,
ktorého prístup chcete použiť, a potom ťuknite na **Uložiť cookies** —
Vivace načíta výsledné cookies relácie a automaticky ich uloží ako
aktívny súbor cookies. Po dokončení ťuknite na **Zavrieť**. Na Androide
je to jediný spôsob, ako vôbec získať nové cookies; na počítači slúži
najmä pre Chrome/Edge v systéme Windows, kde vyššie uvedená funkcia
**Získať cookies z prehliadača** nedokáže ich cookies prečítať — v
oboch prípadoch nie je čo manuálne exportovať ani prenášať z iného
zariadenia.

**Majte na pamäti:**

- Android vôbec nemá obdobu živého úložiska cookies stolového
  prehliadača, z ktorého by sa dalo čítať (úložisko každej aplikácie je
  oddelené od ostatných) — preto to funguje inak než možnosť pre
  počítač: praktickou náhradou je prihlásenie sa *vnútri* vlastného
  vstavaného prehliadača Vivace.
- Na počítači ide o skutočnú, samostatnú reláciu prehliadača, ktorú
  riadi samotná Vivace — citeľne náročnejšiu funkciu ako **Získať
  cookies z prehliadača** (obsahuje vlastný prehliadací engine), takže
  sa oplatí použiť ju najmä tam, kde táto jednoduchšia možnosť
  nefunguje, teda pre Chrome/Edge v systéme Windows.
- YouTube z času na čas vymieňa prihlasovacie cookies každej otvorenej
  stránky YouTube. Po každej výmene uložené cookies prestanú fungovať.
  Preto **Uložiť cookies** najprv otvorí stránku YouTube, ktorá nespúšťa
  žiadne skripty, a až potom cookies uloží. **Zavrieť** zatvorí aj stránku
  YouTube.
- Každé **Prihlásiť sa do YouTube…** spustí novú reláciu, preto sa musíte
  zakaždým prihlásiť znova. Súbor cookies z posledného **Uložiť cookies**
  funguje ďalej, kým neuložíte nové cookies.

### Export cookies do súboru (záložná možnosť na každej platforme)

Pole **Súbor cookies:** vyžaduje obyčajný textový súbor `cookies.txt` v
klasickom formáte Netscape cookie-jar (rovnakom formáte, aký číta
vlastná voľba `--cookies` nástroja yt-dlp) — použite ho, keď ani jedna
z vyššie uvedených možností v reálnom čase nie je dostupná alebo u vás
nefunguje (napr. keď funkcia **Prihlásiť sa do YouTube** nie je vo
vašej verzii Vivace k dispozícii).

**Ako ho vytvoriť:**

1. Prihláste sa na youtube.com vo svojom bežnom prehliadači pomocou účtu,
   ktorého prístup chcete použiť.
2. Nainštalujte rozšírenie prehliadača na export cookies, ktoré zapisuje
   formát Netscape — pre Chrome, Edge alebo Brave vyhľadajte v obchode s
   rozšíreniami vášho prehliadača niečo ako „Get cookies.txt“; pre Firefox
   vyhľadajte „cookies.txt“. Funguje akékoľvek rozšírenie, ktoré jasne
   uvádza, že exportuje v klasickom formáte Netscape `cookies.txt`.
3. S otvorenou kartou youtube.com použite rozšírenie na export cookies pre
   danú stránku a výsledok uložte niekam na disk ako súbor `.txt`.
4. Vo Vivace otvorte *Nastavenia ▸ Sieť ▸ YouTube* a pomocou tlačidla
   **Prehľadávať…** vedľa poľa **Súbor cookies:** tento súbor vyberte.

**Na Androide:** namiesto toho radšej použite **Prihlásiť sa do
YouTube…** vyššie — vôbec nevyžaduje krok exportu/prenosu. Ak aj
napriek tomu chcete postupovať týmto spôsobom: Chrome pre Android
nepodporuje rozšírenia prehliadača,
takže kroky 2 – 3 vyššie nie je možné vykonať priamo na zariadení.
Exportujte `cookies.txt` podľa vyššie uvedeného postupu na stolnom
počítači alebo notebooku a potom tento súbor prenesite do svojho
zariadenia s Androidom (napríklad cez cloudové úložisko, USB kábel
alebo e-mail) predtým, ako v kroku 4 použijete tlačidlo **Prehľadávať…**.

**Majte na pamäti:**

- Súbor `cookies.txt` je v podstate uložená prihlasovacia relácia —
  ktokoľvek, kto tento súbor má, môže konať ako váš účet YouTube, kým
  cookies nevypršia alebo sa neodhlásite. Uchovávajte ho niekde v súkromí a
  nezdieľajte ho.
- Platnosť cookies vyprší. Ak sťahovanie, ktoré predtým fungovalo, začne
  zlyhávať alebo sa vracia k výsledku nižšej kvality/verejnému výsledku,
  exportujte nový súbor `cookies.txt` — alebo, ak je to možné, prepnite sa
  na **Získať cookies z prehliadača** vyššie, aby ste sa tomu úplne
  vyhli.

**Platí pre obe vyššie uvedené metódy:**

- Cookies sa používajú iba pre cestu **sťahovania** (Stiahnuť a prehrať /
  externý nástroj). Vivace zámerne nikdy neposiela cookies v režime
  **streamovania** — adresa URL streamu prihlásenej relácie je viazaná na
  danú reláciu spôsobom, ktorý obyčajný video prehrávač Vivace nedokáže
  otvoriť, takže streamovanie zostáva anonymné bez ohľadu na to, akým
  spôsobom sú cookies nastavené.

## Inštalácia ffmpeg pre sťahovanie z YouTube

Režim **Stiahnuť a prehrať** potrebuje `ffmpeg` na zlúčenie oddelených
video- a audio streamov, ktoré sťahuje yt-dlp, do jedného prehrateľného
súboru — YouTube len zriedka ponúka HD ako jeden spojený stream, takže sa
video stopa a audio stopa sťahujú samostatne a potom sa zlúčia. Pole
**Umiestnenie ffmpeg:** (*Nastavenia ▸ Sieť ▸ YouTube ▸ Stiahnuť a
prehrať*) hovorí yt-dlp, kde ho nájsť; ponechajte ho prázdne, ak chcete
namiesto toho použiť `ffmpeg` zo systémovej premennej PATH.

**Ako nainštalovať ffmpeg:**

1. **Windows** — najjednoduchšou možnosťou je správca balíkov:
   `winget install ffmpeg` (alebo `scoop install ffmpeg` / `choco install
   ffmpeg`). Prípadne si stiahnite predpripravený archív z
   [gyan.dev](https://www.gyan.dev/ffmpeg/builds/) alebo
   [BtbN/FFmpeg-Builds](https://github.com/BtbN/FFmpeg-Builds) a niekam ho
   rozbaľte.
2. **macOS** — `brew install ffmpeg` (Homebrew).
3. **Linux** — nainštalujte ho zo správcu balíkov svojej distribúcie, napr.
   `sudo apt install ffmpeg` (Debian/Ubuntu), `sudo dnf install ffmpeg`
   (Fedora) alebo `sudo pacman -S ffmpeg` (Arch).
4. Ak ste ffmpeg pridali do systémovej premennej PATH, ponechajte pole
   **Umiestnenie ffmpeg:** prázdne. Inak do tohto poľa vložte cestu k
   *priečinku* obsahujúcemu spustiteľný súbor `ffmpeg` (nie samotný
   spustiteľný súbor).
5. Po inštalácii reštartujte Vivace (alebo jednoducho skúste sťahovanie
   znova).

**Majte na pamäti:**

- Ide o závislosť nástroja **yt-dlp**, rovnako ako Deno nižšie — Vivace ho
  vždy iba spúšťa ako externý proces.
- Režim **Streamovanie** nikdy nepotrebuje ffmpeg, pretože prehráva jeden už
  spojený stream; potrebuje ho iba **Stiahnuť a prehrať**, pretože tento
  režim sťahuje video a audio samostatne a zlučuje ich lokálne.
- Ak sťahovanie zlyhá s chybou súvisiacou so zlučovaním, skontrolujte
  najprv umiestnenie ffmpeg — to je najčastejšia príčina, hneď po
  chýbajúcom alebo zastaranom Deno.

## Inštalácia Deno pre sťahovanie z YouTube

Samotný yt-dlp — nielen Vivace — používa samostatné externé prostredie
JavaScript na vyriešenie výziev, ktoré YouTube kladie predtým, než vydá
skutočnú adresu URL na stiahnutie videa. Podľa vlastnej dokumentácie
yt-dlp je spustenie bez neho „zastarané“ (deprecated), no priamo
nezlyhá: dostupnosť formátov sa jednoducho zníži, a to **výrazne pri
prihlásenej (cookie) požiadavke** — presne o taký typ požiadavky ide v
režime **Stiahnuť a prehrať**, ktorý odomyká HD, videá iba pre členov a
videá s vekovým obmedzením. Režim **Streamovanie** nikdy neposiela
cookies (pozri „Cookies pre sťahovanie z YouTube“ vyššie), takže
nejde o tento závažný prípad a bez Deno funguje vo väčšine prípadov
bez problémov. Preto sa pole **Cesta k Deno:** nachádza v *Nastavenia ▸
Sieť ▸ YouTube ▸ Stiahnuť a prehrať*, nie ako všeobecné nastavenie
YouTube. yt-dlp podporuje viacero JS prostredí; Deno je to, ktoré
vyhľadáva predvolene.

**Ako nainštalovať Deno:**

1. Postupujte podľa oficiálnych inštalačných pokynov na stránke
   [docs.deno.com](https://docs.deno.com/runtime/getting_started/installation/)
   pre váš operačný systém (inštalačný skript, alebo správca balíkov ako
   winget/scoop/Homebrew/apt, podľa platformy).
2. Uistite sa, že spustiteľný súbor `deno` skončí v systémovej premennej
   PATH — vyššie uvedené inštalátory to zvyčajne urobia za vás. Vo
   Windows dbajte na to, aby ste získali `deno`, nie `denort` (iný,
   príbuzný spustiteľný súbor, ktorý tu nebude fungovať).
3. Ak radšej nechcete upravovať PATH, ponechajte ho tak, ako je, a
   namiesto toho vložte jeho úplnú cestu do poľa **Cesta k Deno:**
   (*Nastavenia ▸ Sieť ▸ YouTube ▸ Stiahnuť a prehrať*).
4. Po inštalácii reštartujte Vivace (alebo jednoducho skúste sťahovanie
   znova).

**Majte na pamäti:**

- Ide o závislosť nástroja **yt-dlp**, nie priamo Vivace — Vivace vždy
  iba spúšťa yt-dlp ako externý proces a samotné Deno nikdy nevolá.
- yt-dlp vyžaduje primerane novú verziu Deno (v čase písania tohto textu
  2.3.0 alebo novšiu). Ak sa aj po inštalácii pri sťahovaní stále
  zobrazujú chyby zníženej kvality/formátu, skontrolujte `deno --version`
  a v prípade staršej verzie ju aktualizujte.
- Táto požiadavka vyplýva zo zmien na strane YouTube/yt-dlp, nie od
  Vivace — presne z tohto dôvodu existuje pole **Cesta k Deno:**, ktoré
  po nainštalovaní a sprístupnení samotného Deno už nevyžaduje žiadnu
  ďalšiu konfiguráciu.

## Vyhladenie bitmapových titulkov

*Nastavenia ▸ Titulky ▸ Bitmapové titulky* obsahuje voľbu
**Vyhladenie:** (0–3, predvolená hodnota 1) pre titulky zobrazované ako
obrázky, nie ako text — stopy podobrazov DVD, PGS a DVB. To zahŕňa tak
vlastné titulky skutočného disku DVD, ako aj vloženú stopu titulkov
rovnakého typu v bežnom video súbore (napríklad súbor .mp4 so stopou v
kodeku `dvd_subtitle`). Tieto formáty sú vopred vykreslené bitmapové
obrázky vypálené v natívnom rozlíšení štandardnej kvality (SD) pri
vytváraní zdroja — ich okraje môžu po zväčšení na veľkosť moderného
okna vyzerať zubato. Vivace dokáže tieto okraje jemne rozostriť:

- **0** — vypnuté; zobrazuje pôvodnú bitmapu titulkov presne tak, ako
  bola vytvorená.
- **1** (predvolené) — zjemní najhrubšie okraje a text si pritom
  zachová takmer plný jas.
- **2** / **3** — postupne silnejšie rozostrenie.

Táto voľba ovplyvňuje iba bitmapové titulky — nemá žiadny vplyv na
vlastný externý vykresľovač titulkov Vivace (SRT/VTT/ASS) ani na bežné
textové stopy titulkov, ktoré používajú iné vykresľovacie cesty.
