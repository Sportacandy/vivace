# Opcije

Izbornik **Opcije** sadrži postavke i konfiguraciju sučelja.

- **Postavke…** (`Ctrl+P`) — glavni dijalog postavki: Općenito, Sučelje, Titlovi,
  Tipkovnica i miš, Popis za reprodukciju, Pogoni, TV, Vrste datoteka, Ažuriranja,
  Mreža i Napredno. Promjene se primjenjuju odmah; **Odustani** ih vraća.
  - **Općenito ▸ Slika** postavlja zadani način rada za **Raspletanje**
    (Bez / Yadif / Bwdif / Automatski) za novootvorene datoteke —
    promijenite ga za svaku datoteku u *Slika ▸ Raspletanje* (samo Bez/
    Yadif/Bwdif; Automatski se tamo ne nudi, jer ima smisla samo kao
    zadana vrijednost). **Automatski** koristi Bwdif, ali samo na
    sličicama koje datoteka sama označava kao isprepletene, ostavljajući
    progresivne sličice nepromijenjenima.
  - **Općenito ▸ Željeni zvučni zapisi i podnaslovi** postavlja jezike
    među kojima Vivace automatski bira ugrađene zapise datoteke. **Prikaži
    titlove prema zadanom** automatski uključuje podnaslov kada je
    dostupan; njegova podopcija **...ali ne ako je zvuk već na željenom
    jeziku** preskače taj automatski podnaslov kada se njegov jezik
    podudara sa stvarno odabranom audio zapisom — korisno ako već
    razumijete zvuk i ne želite da vas ometa podnaslov na istom jeziku.
    Kada datoteka ima bitmapni i tekstualni zapis podnaslova na istom
    jeziku, na primjer MP4 izrađen iz TV snimke, Vivace odabire bitmapni
    zapis. Bitmapni zapis zadržava položaj i boju podnaslova.
  - **Mreža** sadrži kartice OpenSubtitles, YouTube, Proxy i Emitiranje;
    **Proxy** postavlja neobavezni HTTP ili SOCKS5 proxy koji vrijedi za
    cijelu aplikaciju (pretraga OpenSubtitles, provjera ažuriranja i — samo
    za HTTP — reprodukcija i yt-dlp); **Emitiranje** fiksira ulaz na kojem
    osluškuje *Reprodukcija ▸ Emitiraj na ▸ Pametni telefon/Tablet*.
    Lozinka OpenSubtitles računa i lozinka proxyja sigurno se pohranjuju u
    upravitelju vjerodajnicama vašeg operacijskog sustava, a ne u vlastitim
    postavkama Vivacea.
- **Prikaži ikonu u traci sustava** — održavanje Vivacea dostupnim iz trake sustava.
- **Alatne trake**
  - **Alatna traka** / **Kontrolna traka** — prikaz ili skrivanje svake trake.
  - **Uredi glavnu alatnu traku…** / **Uredi kontrolnu traku…** — odabir gumba
    koji se prikazuju te njihovog redoslijeda i veličine ikona.
- **Statusna traka**
  - **Prikaži statusnu traku** i ono što prikazuje: **Informacije o videu**,
    **Informacije o zvuku**, **Informacije o formatu**, **Informacije o brzini
    prijenosa**, **Brojač sličica**, **Prikaži ukupno vrijeme**, **Prikaži
    preostalo vrijeme** i **Prikaži trenutačno vrijeme s milisekundama**.

**Savjet:** ukupni raspored (Basic / Mini / MPC) bira se u *Postavke ▸ Sučelje*.

## Instalacija i ažuriranje yt-dlp-a

*Postavke ▸ Mreža ▸ YouTube* ima potvrdni okvir **Koristi upravljani yt-dlp** koji
određuje kako Vivace nabavlja i održava program `yt-dlp` koji koristi za
reprodukciju YouTube poveznica:

- **Uključeno** (zadano) — Vivace može instalirati `yt-dlp` umjesto vas i
  održavati ga ažurnim. Polje **Putanja yt-dlp:** fiksirano je na vlastitu
  kopiju Vivacea i ne može se izravno uređivati; koristite gumb
  **Instaliraj / ažuriraj yt-dlp…** (pored potvrdnog okvira) kad god želite
  dohvatiti najnovije službeno izdanje. Postaje dostupna i postavka
  **Automatski ažuriraj yt-dlp:**, koja omogućuje Vivaceu da samostalno
  pokreće ovo ažuriranje — **Nikada**, prije **Svaki put kad se yt-dlp
  pokrene**, ili jednom **dnevno**/**tjedno**. Automatsko ažuriranje
  pokreće se neposredno prije nego što se YouTube URL zapravo razriješi ili
  preuzme, pa prva reprodukcija nakon što ažuriranje dospije potraje malo
  dulje; ako samo ažuriranje ne uspije (npr. nema mreže), Vivace tiho
  nastavlja s verzijom koja je već instalirana, umjesto da blokira
  reprodukciju.
- **Isključeno** — za yt-dlp kojim upravljate sami (npr. instaliran putem
  `pip`-a ili upravitelja paketima vašeg operacijskog sustava). Polje
  **Putanja yt-dlp:** postaje uredivo kako biste ga mogli usmjeriti na tu
  kopiju, a **Automatski ažuriraj yt-dlp** je onemogućeno — Vivace nikada
  ne instalira niti ažurira yt-dlp kojim ne upravlja. Gumb **Instaliraj /
  ažuriraj yt-dlp…** također je onemogućen u ovom načinu rada.

## Instalacija YouTube pružatelja PO tokena

Noviji YouTube videozapisi sve češće zahtijevaju **PO (proof-of-origin)
token** samo da bi se uopće reproducirali — opći zahtjev za mogućnost
reprodukcije, neovisan o kolačićima ili prijavi. Bez njega yt-dlp
prijavljuje da videozapis nije dostupan čak i za običan, anonimni
zahtjev. To vrijedi za **oba** načina rada, i Streaming i Preuzmi i
reproduciraj, za razliku od kolačića (samo za preuzimanje, pogledajte
ispod) ili Dena (uglavnom pitanje načina Preuzmi i reproduciraj,
pogledajte dalje ispod).

*Postavke ▸ Mreža ▸ YouTube* ima gumb **Instaliraj pružatelja PO
tokena…** koji postavlja zajednički projekt **„BgUtils POT Provider”**:
mali yt-dlp dodatak plus skriptu — koja se na zahtjev pokreće putem
Dena, istog programa opisanog dalje ispod — koja omogućuje yt-dlp-u da
automatski generira token. Kliknite ga, pričekajte da kratki postupak
preuzimanja i izgradnje završi, i gotovo je; oznaka gumba mijenja se u
**Ponovno instaliraj / ažuriraj pružatelja PO tokena…** nakon
instalacije, za slučaj da kasnije zatreba ažuriranje.

**Imajte na umu:**

- Ovo zahtijeva ispravno instaliran Deno (pogledajte „Instalacija Dena
  za YouTube preuzimanja” ispod) — gumb preuzima i izgrađuje vlastitu
  skriptu pružatelja, koju yt-dlp zatim pokreće putem Dena kad god
  videozapis stvarno zatreba token.
- Ne treba svaki videozapis PO token, pa reprodukcija može raditi
  ispravno i bez ovoga instaliranog — no ako videozapis prijavljuje da
  nije dostupan dok se drugdje reproducira bez problema, vrijedi ga
  instalirati.
- **Na Androidu** ovo je već ugrađeno u Vivace i postavljeno automatski
  — nema se što instalirati niti postoji odgovarajući gumb; jednostavno
  radi.

## Kolačići za YouTube preuzimanja

Načini rada YouTubea **Preuzmi i reproduciraj** i **vanjski alat** mogu
se ponašati kao da ste prijavljeni — potrebno za videozapise s dobnim
ograničenjem, samo za članove ili na drugi način vezane uz račun, a to
je i ono što otključava potpuna HD/4K preuzimanja. Vivace podržava tri
načina za dostavu kolačića (svi u *Postavke ▸ Mreža ▸ YouTube*):
**Preuzmi kolačiće iz preglednika** na Windowsima/Linuxu/macOS-u,
**Prijava na YouTube…** na Androidu i ručni izvoz datoteke
`cookies.txt` kao rezervna opcija posvuda.

### Preuzimanje kolačića iz preglednika (preporučeno na Windowsima/Linuxu/macOS-u)

Padajući izbornik **Preuzmi kolačiće iz preglednika:** navodi Firefox,
Chrome, Edge, Brave, Chromium, Opera, Safari, Vivaldi i Whale. Odaberite
svoj preglednik i Vivace uživo čita njegove kolačiće, svaki put — ništa
za izvoziti, ništa što zastarijeva.

**Imajte na umu:**

- YouTube je znatno skratio trajanje vlastitih kolačića, pa prethodno
  izvezena datoteka `cookies.txt` (pogledajte ispod) može zastarjeti
  unutar nekoliko dana — ova opcija to potpuno izbjegava čitajući
  izravno preglednikovu vlastitu, uvijek ažurnu pohranu kolačića.
- **Na Windowsima ovdje zapravo radi samo Firefox.** Chrome, Edge i
  drugi preglednici temeljeni na Chromiumu na Windowsima šifriraju
  svoje kolačiće na način vezan uz sam binarni program preglednika
  („App-Bound Encryption”, Chrome 127+) — to onemogućuje yt-dlp-u, i
  svakom drugom vanjskom alatu, da ih uopće čita. To je ograničenje na
  strani Chromea; ni sami razvijatelji yt-dlp-a ne mogu ga zaobići.
  Chrome/Edge na Linuxu i macOS-u nisu time pogođeni i rade normalno.
- Odabir preglednika ovdje ima prednost nad poljem **Datoteka
  kolačića:** ispod, kada su oba postavljena.
- **Uopće ne radi na Androidu, a ne radi ni s Chromeom/Edgeom na
  Windowsima** — za oba slučaja pogledajte **Prijava na YouTube**
  ispod.

### Prijava na YouTube (Android, i rezervna opcija za Chrome/Edge na Windowsima)

*Postavke ▸ Mreža ▸ YouTube* ima gumb **Prijava na YouTube…** (pored
polja za datoteku kolačića) koji unutar samog Vivacea otvara pravu
stranicu za prijavu — putem ugrađenog, izvornog WebViewa operacijskog
sustava na Androidu, ili putem priloženog Chromium prikaza (QtWebEngine)
na Windowsima/Linuxu/macOS-u. Prijavite se s računom čiji pristup
želite koristiti, a zatim dodirnite **Spremi kolačiće** — Vivace čita
dobivene kolačiće sesije i automatski ih sprema kao aktivnu datoteku
kolačića. Dodirnite **Zatvori** kad završite. Na Androidu je ovo
jedini način da se uopće dobiju svježi kolačići; na stolnim računalima
uglavnom služi za Chrome/Edge na Windowsima, gdje gornja opcija
**Preuzimanje kolačića iz preglednika** ne može pročitati njihove
kolačiće — u svakom slučaju, ništa se ne izvozi niti ručno prenosi s
drugog uređaja.

**Imajte na umu:**

- Android nema nikakav ekvivalent pohrani kolačića uživo iz stolnog
  preglednika iz koje bi se moglo čitati (pohrana svake aplikacije
  izolirana je od pohrane svih drugih aplikacija), zbog čega ovo radi
  drukčije nego stolna opcija — prijava *unutar* Vivaceova vlastitog
  ugrađenog preglednika praktična je zamjena.
- Na stolnom računalu ovo je prava, zasebna sesija preglednika koju
  kontrolira sam Vivace — funkcija koja je uistinu zahtjevnija od
  **Preuzimanja kolačića iz preglednika** (uključuje vlastiti motor
  preglednika), pa je uglavnom vrijedno koristiti je ondje gdje ta
  jednostavnija opcija ne radi, odnosno s Chromeom/Edgeom na
  Windowsima.
- YouTube povremeno zamjenjuje kolačiće za prijavu svake otvorene YouTube
  stranice. Nakon svake zamjene spremljeni kolačići prestaju raditi. Zato
  **Spremi kolačiće** najprije otvara YouTube stranicu koja ne pokreće
  skripte, a tek zatim sprema kolačiće. **Zatvori** zatvara i YouTube
  stranicu.
- Svaka **Prijava na YouTube…** pokreće novu sesiju, pa se svaki put
  morate ponovno prijaviti. Datoteka kolačića od posljednjeg **Spremi
  kolačiće** radi i dalje dok ne spremite nove kolačiće.

### Izvoz kolačića u datoteku (rezervna opcija na svakoj platformi)

Polje **Datoteka kolačića:** očekuje običnu tekstualnu datoteku
`cookies.txt` u klasičnom Netscape formatu kolačića (isti format koji
čita vlastita opcija `--cookies` alata yt-dlp) — upotrijebite ovo kada
nijedna od gornjih opcija uživo nije dostupna ili ne radi za vas (npr.
ako **Prijava na YouTube** nije dostupna u vašoj verziji Vivacea).

**Kako ga izraditi:**

1. Prijavite se na youtube.com u svom svakodnevnom pregledniku, s
   računom čiji pristup želite koristiti.
2. Instalirajte proširenje preglednika za izvoz kolačića koje piše u
   Netscape formatu — za Chrome, Edge ili Brave potražite u trgovini
   proširenja svog preglednika nešto poput „Get cookies.txt”; za
   Firefox potražite „cookies.txt”. Svako proširenje koje jasno navodi
   da izvozi u klasičnom Netscape formatu `cookies.txt` će funkcionirati.
3. Dok je youtube.com otvoren u kartici, upotrijebite proširenje za
   izvoz kolačića za tu web-lokaciju i spremite rezultat kao datoteku
   `.txt` negdje na disku.
4. U Vivaceu otvorite *Postavke ▸ Mreža ▸ YouTube* i upotrijebite
   **Pregledaj…** pored **Datoteka kolačića:** za odabir te datoteke.

**Na Androidu:** umjesto ovoga radije upotrijebite **Prijava na
YouTube…** iznad — uopće ne zahtijeva korak izvoza/prijenosa. Ako ipak
želite postupiti na ovaj način, imajte na umu da Chrome za Android ne
podržava proširenja preglednika, pa se koraci 2–3 iznad ne mogu izvesti
na samom uređaju: izvezite `cookies.txt` na stolnom ili prijenosnom
računalu kako je opisano iznad, a zatim prenesite tu datoteku na svoj
Android uređaj (npr. putem pohrane u oblaku, USB kabela ili e-pošte)
prije nego što upotrijebite **Pregledaj…** u koraku 4.

**Imajte na umu:**

- Datoteka `cookies.txt` zapravo je spremljena prijavljena sesija —
  bilo tko tko posjeduje tu datoteku može djelovati kao vaš YouTube
  račun sve dok kolačići ne isteknu ili se ne odjavite. Čuvajte je na
  privatnom mjestu i nemojte je dijeliti.
- Kolačići istječu. Ako preuzimanja koja su prije radila počnu ne
  uspijevati ili se vrate na rezultat niže kvalitete/javni rezultat,
  izvezite novu datoteku `cookies.txt` — ili, ako je dostupno, prijeđite
  na **Preuzmi kolačiće iz preglednika** iznad kako biste to potpuno
  izbjegli.

**Odnosi se na obje metode iznad:**

- Kolačići se koriste samo za put **preuzimanja** (Preuzmi i
  reproduciraj / vanjski alat). Vivace namjerno nikada ne šalje
  kolačiće u načinu **streaminga** — URL streama s prijavljenim
  korisnikom vezan je uz tu sesiju na način koji jednostavni
  videoplayer Vivacea ne može otvoriti, pa streaming ostaje anoniman
  čak i ako su kolačići konfigurirani na bilo koji od ta dva načina.

## Instalacija ffmpeg-a za YouTube preuzimanja

Način rada **Preuzmi i reproduciraj** zahtijeva `ffmpeg` za spajanje
zasebnih video i audio zapisa koje yt-dlp preuzima u jednu datoteku
spremnu za reprodukciju — YouTube rijetko nudi HD kao jedan spojeni
zapis, pa se video zapis i audio zapis preuzimaju odvojeno, a zatim
spajaju. Polje **Lokacija ffmpeg:** (*Postavke ▸ Mreža ▸ YouTube ▸
Preuzmi i reproduciraj*) govori yt-dlp-u gdje ga pronaći; ostavite
prazno da se koristi `ffmpeg` sa sistemske PATH varijable.

**Instalacija ffmpeg-a:**

1. **Windows** — najjednostavnija je opcija upravitelj paketima:
   `winget install ffmpeg` (ili `scoop install ffmpeg` /
   `choco install ffmpeg`). Alternativno, preuzmite gotovu arhivu s
   [gyan.dev](https://www.gyan.dev/ffmpeg/builds/) ili
   [BtbN/FFmpeg-Builds](https://github.com/BtbN/FFmpeg-Builds) i
   raspakirajte je negdje.
2. **macOS** — `brew install ffmpeg` (Homebrew).
3. **Linux** — instalirajte ga putem upravitelja paketima svoje
   distribucije, npr. `sudo apt install ffmpeg` (Debian/Ubuntu),
   `sudo dnf install ffmpeg` (Fedora), ili `sudo pacman -S ffmpeg`
   (Arch).
4. Ako ste dodali ffmpeg u sistemsku PATH varijablu, ostavite
   **Lokacija ffmpeg:** prazno. U suprotnom, zalijepite putanju do
   *mape* koja sadrži izvršnu datoteku `ffmpeg` (ne samu izvršnu
   datoteku) u to polje.
5. Ponovno pokrenite Vivace (ili samo pokušajte preuzimanje ponovno)
   nakon instalacije.

**Zapamtite:**

- Ovo je ovisnost o **yt-dlp-u**, poput Dena ispod — Vivace ga uvijek
  pokreće samo kao vanjski proces.
- Način **strujanja** nikada ne zahtijeva ffmpeg, jer reproducira jedan
  već spojeni zapis; potreban je samo za **Preuzmi i reproduciraj**,
  jer taj način dohvaća video i audio odvojeno i spaja ih lokalno.
- Ako preuzimanje ne uspije uz grešku povezanu sa spajanjem, prvo
  provjerite lokaciju ffmpeg-a — to je najčešći uzrok, osim
  nedostajućeg ili zastarjelog Dena.

## Instalacija Deno-a za YouTube preuzimanja

Sam yt-dlp — ne samo Vivace — koristi zaseban vanjski JavaScript izvršni
sustav za rješavanje izazova koje YouTube postavlja prije nego što otkrije
stvarni URL za preuzimanje videozapisa. Prema vlastitoj dokumentaciji
yt-dlp-a, pokretanje bez njega je "zastarjelo", no ne dovodi izravno do
neuspjeha: dostupnost formata jednostavno je smanjena, i to **znatno za
prijavljeni (kolačić) zahtjev** — upravo onu vrstu zahtjeva koju način rada
**Preuzmi i reproduciraj** upućuje kako bi otključao HD, sadržaj samo za
članove i videozapise s dobnim ograničenjem. Način **streaminga** nikada ne
šalje kolačiće (pogledajte "Kolačići za YouTube preuzimanja" iznad),
pa to nije ozbiljan slučaj i u većini slučajeva funkcionira dobro i bez
Dena. Zato se polje **Putanja do Deno-a:** nalazi pod *Postavke ▸ Mreža ▸
YouTube ▸ Preuzmi i reproduciraj*, a ne kao opća YouTube postavka. yt-dlp
podržava nekoliko JS izvršnih sustava; Deno je onaj koji po zadanom traži.

**Instalacija Dena:**

1. Slijedite službene upute za instalaciju na
   [docs.deno.com](https://docs.deno.com/runtime/getting_started/installation/)
   za svoj operacijski sustav (instalacijska skripta ili upravitelj
   paketima poput winget/scoop/Homebrew/apt, ovisno o platformi).
2. Provjerite da se izvršna datoteka `deno` nalazi na sistemskoj PATH
   varijabli — gornji instalacijski programi to obično učine umjesto vas.
   Na Windowsima svakako preuzmite `deno`, a ne `denort` (drugu, povezanu
   izvršnu datoteku koja ovdje ne funkcionira).
3. Ako radije ne biste mijenjali PATH, ostavite ga kakav jest i umjesto
   toga zalijepite punu putanju u polje **Putanja do Deno-a:** (*Postavke ▸
   Mreža ▸ YouTube ▸ Preuzmi i reproduciraj*).
4. Ponovno pokrenite Vivace (ili samo pokušajte preuzimanje ponovno) nakon
   instalacije.

**Zapamtite:**

- Ovo je ovisnost o **yt-dlp-u**, a ne izravno o Vivaceu — Vivace uvijek
  pokreće yt-dlp samo kao vanjski proces i nikada sam ne poziva Deno.
- yt-dlp zahtijeva razmjerno noviju verziju Dena (2.3.0 ili noviju u
  trenutku pisanja). Ako preuzimanja i nakon instalacije i dalje pokazuju
  smanjenu kvalitetu/greške formata, provjerite `deno --version` i
  ažurirajte ga ako je stariji.
- Ovaj zahtjev proizlazi iz promjena na strani YouTubea/yt-dlp-a, a ne
  Vivacea — isto polje **Putanja do Deno-a:** postoji upravo iz tog
  razloga i ne zahtijeva daljnju konfiguraciju nakon što je sam Deno
  instaliran i dostupan.

## Zaglađivanje bitmap titlova

*Postavke ▸ Titlovi ▸ Bitmap titlovi* ima postavku **Zaglađivanje:**
(0–3, zadano 1) za titlove koji se prikazuju kao slike, a ne kao tekst
-- zapisi DVD podslike, PGS i DVB. To obuhvaća i vlastite titlove
pravog DVD diska i ugrađeni zapis titlova iste vrste u običnoj video
datoteci (npr. .mp4 datoteci sa zapisom u kodeku `dvd_subtitle`). Ovi
formati su unaprijed prikazane bitmap slike, snimljene u izvornoj
standardnoj razlučivosti (SD) prilikom izrade izvora -- njihovi rubovi
mogu izgledati nazubljeno kada se povećaju na veličinu suvremenog
prozora. Vivace može primijeniti blago zamućenje kako bi zagladio te
rubove:

- **0** — isključeno; prikazuje izvornu bitmap sliku titlova točno
  onako kako je izrađena.
- **1** (zadano) — zaglađuje najgrublje rubove uz zadržavanje gotovo
  potpune svjetline teksta.
- **2** / **3** — postupno jače zamućenje.

Ova postavka utječe samo na bitmap titlove — nema nikakav učinak na
Vivaceov vlastiti vanjski prikazivač titlova (SRT/VTT/ASS) niti na
obične tekstualne staze titlova, koje obje koriste drugačije putanje
prikazivanja.
