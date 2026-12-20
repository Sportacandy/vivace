# Beállítások menü

A **Beállítások** menü tartalmazza a beállításokat és a felület konfigurációját.

- **Beállítások…** (`Ctrl+P`) — a fő beállítások párbeszédpanel: Általános,
  Felület, Felirat, Billentyűzet és egér, Lejátszási lista, Meghajtók, TV,
  Fájltípusok, Frissítések, Hálózat és Speciális. A módosítások azonnal
  érvénybe lépnek; a **Mégse** visszavonja őket.
  - **Általános ▸ Videó** beállítja a **Deinterlace** alapértelmezett módját
    (Nincs / Yadif / Bwdif / Automatikus) az újonnan megnyitott fájlokhoz —
    fájlonként a *Videó ▸ Deinterlace* alatt módosítható (csak
    Nincs/Yadif/Bwdif; az Automatikus itt nem elérhető, mivel csak
    alapértelmezettként van értelme). Az **Automatikus** a Bwdifet használja,
    de csak azokon a képkockákon, amelyeket a fájl maga jelöl
    váltottsorosként, a progresszív képkockákat érintetlenül hagyva.
  - **Általános ▸ Preferált hang és feliratok** beállítja azokat a
    nyelveket, amelyek közül Vivace automatikusan választ a fájl beágyazott
    sávjai közül. **Feliratok megjelenítése alapértelmezés szerint**
    automatikusan bekapcsol egy feliratot, ha elérhető; ennek alopciója,
    **...de ne akkor, ha a hang már egy preferált nyelven van**, kihagyja
    ezt az automatikus feliratot, ha annak nyelve megegyezik a ténylegesen
    kiválasztott hangsávval — hasznos, ha már érti a hangot, és nem
    szeretné, hogy egy azonos nyelvű felirat elvonja a figyelmét.
    Ha egy fájlban azonos nyelvű bittérképes és szöveges feliratsáv is
    van, például egy tévéfelvételből készült MP4-ben, a Vivace a
    bittérképes sávot választja. A bittérképes sáv megőrzi a feliratok
    helyzetét és színét.
  - A **Hálózat** oldal az OpenSubtitles, YouTube, Proxy és Átküldés füleket
    tartalmazza; a **Proxy** fül egy opcionális HTTP- vagy SOCKS5-proxyt
    állít be, amely az egész alkalmazásra érvényes (OpenSubtitles-keresés,
    frissítésellenőrzés, valamint — csak HTTP esetén — lejátszás és yt-dlp);
    az **Átküldés** fül rögzíti azt a portot, amelyet a *Lejátszás ▸ Átküldés
    ide ▸ Okostelefon/Tablet* figyel. Az OpenSubtitles-fiók jelszava és a
    proxy jelszava biztonságosan, az operációs rendszer
    hitelesítőadat-kezelőjében tárolódik, nem a Vivace saját beállításaiban.
- **Ikon megjelenítése a tálcán** — a Vivace elérhető marad a tálcáról.
- **Eszköztárak**
  - **Eszköztár** / **Vezérlősáv** — az egyes sávok megjelenítése vagy elrejtése.
  - **Fő eszköztár szerkesztése…** / **Vezérlősáv szerkesztése…** — válassza ki,
    mely gombok jelenjenek meg, valamint sorrendjüket és ikonméretüket.
- **Állapotsor**
  - **Állapotsor megjelenítése** és a megjelenítettek: **Videóinformáció**,
    **Hanginformáció**, **Formátuminformáció**, **Bitráta-információ**,
    **Képkockaszámláló**, **Teljes idő megjelenítése**, **Hátralévő idő
    megjelenítése** és **Aktuális idő megjelenítése ezredmásodperccel**.

**Tipp:** az általános elrendezést (Basic / Mini / MPC) a *Beállítások ▸ Felület* alatt választhatja ki.

## A yt-dlp telepítése és frissítése

A *Beállítások ▸ Hálózat ▸ YouTube* lapon található a **Felügyelt yt-dlp
használata** jelölőnégyzet, amely meghatározza, hogyan szerzi be és
tartja karban a Vivace a YouTube-linkek lejátszásához használt `yt-dlp`
programot:

- **Bekapcsolva** (alapértelmezett) — a Vivace képes telepíteni a
  `yt-dlp`-t, és naprakészen tartani. A **yt-dlp útvonala:** mező a
  Vivace saját másolatára van rögzítve, és nem szerkeszthető közvetlenül;
  a legújabb hivatalos kiadás lekéréséhez használd a **yt-dlp
  telepítése/frissítése…** gombot (a jelölőnégyzet mellett). A **yt-dlp
  automatikus frissítése:** beállítás is elérhetővé válik, amellyel a
  Vivace saját maga elvégezheti ezt a frissítést: **Soha**, **Minden
  yt-dlp-futtatáskor**, **Naponta egyszer** vagy **Hetente egyszer**. Az
  automatikus frissítés közvetlenül azelőtt fut le, hogy egy YouTube-URL
  ténylegesen feloldásra vagy letöltésre kerülne, így az első lejátszás
  azután, hogy a frissítés esedékessé válik, kicsit tovább tart; ha maga
  a frissítés meghiúsul (pl. nincs hálózati kapcsolat), a Vivace csendben
  a már telepített verzióval folytatja, ahelyett hogy blokkolná a
  lejátszást.
- **Kikapcsolva** — a magad kezelte yt-dlp-hez (pl. `pip`-pel vagy az
  operációs rendszer csomagkezelőjével telepítve). A **yt-dlp útvonala:**
  mező szerkeszthetővé válik, hogy arra a másolatra tudj mutatni, a
  **yt-dlp automatikus frissítése** pedig letiltásra kerül — a Vivace
  soha nem telepít vagy frissít olyan yt-dlp-t, amelyet nem ő kezel. A
  **yt-dlp telepítése/frissítése…** gomb szintén le van tiltva ebben a
  módban.

## A YouTube PO token-szolgáltatójának telepítése

Az újabb YouTube-videók egyre gyakrabban megkövetelnek egy **PO
(proof-of-origin) tokent** már a lejátszáshoz is — ez egy általános
lejátszhatósági követelmény, függetlenül a sütiktől vagy a
bejelentkezéstől. Enélkül a yt-dlp elérhetetlennek jelzi a videót, még
egy hétköznapi, névtelen kérés esetén is. Ez **mindkét** — Adatfolyam és
Letöltés és lejátszás — módra vonatkozik, ellentétben a sütikkel (csak
letöltéshez, lásd lent) vagy a Denóval (elsősorban a Letöltés és
lejátszás módot érinti, lásd lejjebb).

A *Beállítások ▸ Hálózat ▸ YouTube* lapon található a **PO
token-szolgáltató telepítése…** gomb, amely beállítja a közösségi
**„BgUtils POT Provider”** projektet: egy kis yt-dlp-bővítményt és egy
szkriptet — amelyet igény szerint a Deno futtat, ugyanaz a program,
amelyet lejjebb tárgyalunk —, hogy a yt-dlp automatikusan tudjon
generálni egy tokent. Kattints rá, várd meg, amíg a rövid letöltési és
build folyamat befejeződik, és kész is; a gomb felirata **PO
token-szolgáltató újratelepítése/frissítése…**-re változik, miután
telepítve lett, arra az esetre, ha egy későbbi frissítésre szükség
lenne.

**Ne feledd:**

- Ehhez egy működő Deno-telepítés szükséges (lásd lentebb a „Deno
  telepítése YouTube-letöltésekhez” szakaszt) — a gomb letölti és
  buildeli a szolgáltató saját szkriptjét, amelyet a yt-dlp aztán a
  Denón keresztül futtat, amikor egy videónak ténylegesen szüksége van
  egy tokenre.
- Nem minden videóhoz szükséges PO token, így a lejátszás enélkül is
  jól működhet — de ha egy videó elérhetetlennek jelzi magát, miközben
  máshol rendben lejátszható, érdemes telepíteni ezt.
- **Androidon** ez a Vivace-hoz van csomagolva, és automatikusan
  beállításra kerül — nincs mit telepíteni, és nincs hozzá tartozó gomb;
  egyszerűen működik.

## Cookie-k YouTube-letöltésekhez

A **Letöltés és lejátszás** és a **külső eszköz** YouTube-módok úgy
tudnak viselkedni, mintha be lennél jelentkezve — ez szükséges a
korhatáros, csak tagoknak elérhető vagy más módon fiókhoz kötött
videókhoz, és ez teszi lehetővé a teljes HD/4K letöltéseket is. A Vivace
három módot támogat a sütik megadására (mindegyik a *Beállítások ▸
Hálózat ▸ YouTube* alatt): **Sütik lekérése böngészőből**
Windows/Linux/macOS alatt, **Bejelentkezés a YouTube-ba…** Androidon,
és egy `cookies.txt` fájl kézi exportálása tartalék megoldásként
mindenhol.

### Sütik lekérése böngészőből (Windows/Linux/macOS alatt ajánlott)

A **Sütik lekérése böngészőből:** legördülő menü a Firefoxot, a Chrome-ot,
az Edge-et, a Brave-et, a Chromiumot, az Operát, a Safarit, a Vivaldit és
a Whale-t sorolja fel. Válaszd ki a böngésződet, és a Vivace élőben,
minden alkalommal beolvassa a sütijeit — nincs mit exportálni, és semmi
nem évül el.

**Ne feledd:**

- A YouTube jelentősen lerövidítette a saját sütijeinek élettartamát,
  így egy korábban exportált `cookies.txt` fájl (lásd lent) néhány napon
  belül elévülhet — ez a lehetőség teljesen elkerüli ezt azáltal, hogy a
  böngésző saját, mindig aktuális sütitárolóját olvassa.
- **Windows alatt csak a Firefox működik ténylegesen ehhez.** A Chrome,
  az Edge és más Chromium-alapú böngészők Windows alatt a böngésző saját
  futtatható fájljához kötötten titkosítják a sütiket
  („App-Bound Encryption”, Chrome 127+) — ez megakadályozza, hogy a
  yt-dlp, és bármely más külső eszköz, egyáltalán beolvassa őket. Ez egy
  Chrome oldali korlátozás; ezt még a yt-dlp fejlesztői sem tudják
  megkerülni. A Linuxon és macOS-en futó Chrome/Edge ezt nem érinti.
- A böngésző kiválasztása itt elsőbbséget élvez a lenti **Sütifájl:**
  mezővel szemben, ha mindkettő be van állítva.
- **Androidon egyáltalán nem működik, és nem működik Windows alatti
  Chrome-mal/Edge-dzsel sem** — mindkét esetben lásd lent a
  **Bejelentkezés a YouTube-ba** részt.

### Bejelentkezés a YouTube-ba (Android, és tartalék megoldás Windows alatti Chrome-hoz/Edge-hez)

A *Beállítások ▸ Hálózat ▸ YouTube* lapon található egy **Bejelentkezés
a YouTube-ba…** gomb (a sütifájl mező mellett), amely egy valódi
bejelentkezési oldalt nyit meg magán a Vivace-on belül — Androidon egy
beágyazott, natív operációsrendszer-WebView segítségével, Windows/
Linux/macOS alatt pedig egy mellékelt, Chromium-alapú nézet
(QtWebEngine) segítségével. Jelentkezz be azzal a fiókkal, amelynek
hozzáférését használni szeretnéd, majd koppints a **Sütik mentése**
gombra — a Vivace beolvassa a keletkezett munkamenet-sütiket, és
automatikusan elmenti őket aktív sütifájlként. Ha végeztél, koppints a
**Bezár** gombra. Androidon ez az egyetlen mód friss sütik
megszerzésére; asztali gépen elsősorban a Windows alatti Chrome/Edge
esetén hasznos, ahol a fenti **Sütik lekérése böngészőből** nem tudja
beolvasni azok sütijeit — mindkét esetben nincs mit exportálni, és
nincs mit kézzel átvinni egy másik eszközről.

**Ne feledd:**

- Androidon egyáltalán nincs megfelelője az asztali böngésző élő
  sütitárolójának, amelyből olvasni lehetne (minden alkalmazás tárhelye
  el van szigetelve az összes többi alkalmazásétól), ezért működik ez
  másképp, mint az asztali lehetőség — a bejelentkezés *magán a Vivace
  saját beágyazott böngészőjén belül* a gyakorlati helyettesítő
  megoldás.
- Asztali gépen ez egy valódi, önálló böngészőmunkamenet, amelyet
  maga a Vivace vezérel — valódi értelemben nehezebb funkció, mint a
  **Sütik lekérése böngészőből** (saját böngészőmotort is tartalmaz),
  ezért elsősorban ott érdemes használni, ahol az egyszerűbb megoldás
  nem működik, vagyis a Windows alatti Chrome/Edge esetén.
- A YouTube időnként lecseréli minden megnyitott YouTube-oldal
  bejelentkezési cookie-jait. Minden csere után a mentett cookie-k
  használhatatlanná válnak. Ezért a **Sütik mentése** először egy
  szkripteket nem futtató YouTube-oldalt nyit meg, és csak utána menti a
  cookie-kat. A **Bezár** a YouTube-oldalt is bezárja.
- Minden **Bejelentkezés a YouTube-ba…** új munkamenetet indít, ezért
  minden alkalommal újra be kell jelentkezni. A legutóbbi **Sütik
  mentése** által mentett cookie-fájl addig működik, amíg új cookie-kat
  nem ment.

### Sütik exportálása fájlba (tartalék megoldás minden platformon)

A **Sütifájl:** mező egy egyszerű szöveges `cookies.txt` fájlt vár a
klasszikus Netscape süti-formátumban (ugyanaz a formátum, amelyet a
yt-dlp saját `--cookies` kapcsolója is olvas) — akkor használd, ha a
fenti élő lehetőségek egyike sem érhető el vagy nem működik nálad (pl.
ha a **Bejelentkezés a YouTube-ba** nem érhető el a Vivace adott
buildjében).

**Létrehozás menete:**

1. Jelentkezz be a youtube.com oldalra a mindennapi böngésződben, azzal
   a fiókkal, amelynek hozzáférését használni szeretnéd.
2. Telepíts egy süti-exportáló böngészőbővítményt, amely Netscape
   formátumban ír — Chrome, Edge vagy Brave esetén keress a böngésződ
   bővítménybolt­jában valami olyasmit, mint a „Get cookies.txt”;
   Firefoxhoz keress rá a „cookies.txt”-re. Bármelyik bővítmény
   megfelel, amely egyértelműen jelzi, hogy a klasszikus Netscape
   `cookies.txt` formátumban exportál.
3. Miközben a youtube.com egy lapon nyitva van, használd a bővítményt a
   sütik exportálásához az adott oldalhoz, és mentsd az eredményt egy
   `.txt` fájlba valahová a lemezre.
4. A Vivace-ban nyisd meg a *Beállítások ▸ Hálózat ▸ YouTube* lapot, és
   használd a **Sütifájl:** melletti **Tallózás…** gombot a fájl
   kiválasztásához.

**Androidon:** inkább a fenti **Bejelentkezés a YouTube-ba…** funkciót
használd — annak egyáltalán nincs szüksége külön exportálási/átviteli
lépésre. Ha mégis ezen a módon szeretnéd megtenni, vedd figyelembe,
hogy az Android Chrome nem támogatja a böngészőbővítményeket, így a
fenti 2–3. lépést nem lehet magán az eszközön elvégezni. Exportáld
a `cookies.txt` fájlt egy asztali vagy laptop számítógépen a fent
leírtak szerint, majd vidd át azt a fájlt az Android-eszközödre (pl.
felhőtárhelyen, USB-kábelen vagy e-mailben keresztül), mielőtt a 4.
lépésben használnád a **Tallózás…** gombot.

**Ne feledd:**

- A `cookies.txt` fájl gyakorlatilag egy elmentett bejelentkezési
  munkamenet — bárki, akinek megvan a fájl, felhasználhatja a YouTube
  fiókodat, amíg a sütik le nem járnak, vagy ki nem jelentkezel. Tárold
  privát helyen, és ne oszd meg senkivel.
- A sütik lejárnak. Ha a korábban működő letöltések hibázni kezdenek,
  vagy alacsonyabb minőségű/nyilvános eredményre esnek vissza, exportálj
  egy friss `cookies.txt` fájlt — vagy válts a fenti **Sütik lekérése
  böngészőből** lehetőségre, ha elérhető, hogy ezt teljesen elkerüld.

**Mindkét fenti módszerre érvényes:**

- A sütiket csak a **letöltési** útvonal használja (Letöltés és
  lejátszás / külső eszköz). A Vivace szándékosan soha nem küld sütiket
  **Adatfolyam** módban — egy bejelentkezett stream URL úgy kötődik
  ahhoz a munkamenethez, hogy a Vivace egyszerű videólejátszója nem
  tudja megnyitni, így a streamelés névtelen marad, függetlenül attól,
  hogy melyik módszer van beállítva.

## ffmpeg telepítése YouTube-letöltésekhez

A **Letöltés és lejátszás** módhoz szükség van az `ffmpeg` programra,
hogy összefésülje a yt-dlp által letöltött külön videó- és
hangfolyamokat egyetlen lejátszható fájllá — a YouTube ritkán kínálja a
HD-t egyetlen kombinált folyamként, ezért egy videosáv és egy hangsáv
külön kerül letöltésre, majd összefésülésre. A **ffmpeg helye:** mező
(*Beállítások ▸ Hálózat ▸ YouTube ▸ Letöltés és lejátszás*) megmondja a
yt-dlp-nek, hol találja meg a programot; hagyd üresen, ha inkább a
rendszer PATH változójában található `ffmpeg`-et szeretnéd használni.

**A ffmpeg telepítése:**

1. **Windows** — a legegyszerűbb megoldás egy csomagkezelő:
   `winget install ffmpeg` (vagy `scoop install ffmpeg` / `choco install
   ffmpeg`). Alternatívaként letölthetsz egy előre elkészített
   archívumot innen: [gyan.dev](https://www.gyan.dev/ffmpeg/builds/)
   vagy [BtbN/FFmpeg-Builds](https://github.com/BtbN/FFmpeg-Builds), és
   kicsomagolhatod valahová.
2. **macOS** — `brew install ffmpeg` (Homebrew).
3. **Linux** — telepítsd a disztribúciód csomagkezelőjéből, pl. `sudo
   apt install ffmpeg` (Debian/Ubuntu), `sudo dnf install ffmpeg`
   (Fedora) vagy `sudo pacman -S ffmpeg` (Arch).
4. Ha hozzáadtad az ffmpeget a rendszer PATH-jához, hagyd üresen a
   **ffmpeg helye:** mezőt. Ellenkező esetben illeszd be a mezőbe a
   `ffmpeg` végrehajtható fájlt tartalmazó *mappa* elérési útját (ne
   magát a végrehajtható fájlt).
5. Telepítés után indítsd újra a Vivace-ot (vagy egyszerűen próbáld újra
   a letöltést).

**Ne feledd:**

- Ez a **yt-dlp** függősége, akárcsak az alább következő Deno — a
  Vivace csak külső folyamatként futtatja.
- Az **Adatfolyam** mód soha nem igényel ffmpeget, mivel egy már
  összefésült folyamot játszik le; csak a **Letöltés és lejátszás** mód
  igényli, mert ez a mód külön tölti le a videót és a hangot, majd
  helyben fésüli össze őket.
- Ha egy letöltés összefésüléssel kapcsolatos hibával meghiúsul, először
  ellenőrizd az ffmpeg helyét — ez a leggyakoribb ok, a hiányzó vagy
  elavult Deno mellett.

## Deno telepítése YouTube-letöltésekhez

Maga a yt-dlp — nem csak a Vivace — egy külön, külső JavaScript
futtatókörnyezetet használ azoknak a kihívásoknak a megoldására, amelyeket
a YouTube állít, mielőtt kiadná egy videó valódi letöltési URL-jét. A
yt-dlp saját dokumentációja szerint a futtatókörnyezet nélküli futtatás
„elavult”, de nem hiúsul meg teljesen: a formátumok elérhetősége
egyszerűen csökken, és ez **különösen súlyos egy bejelentkezett (süti
alapú) kérés esetén** — pontosan az ilyen típusú kérést használja a
**Letöltés és lejátszás** mód a HD-, csak tagoknak elérhető és
korhatáros videók feloldásához. Az **Adatfolyam** mód soha nem küld
sütiket (lásd a fenti „Cookie-k YouTube-letöltésekhez”
szakaszt), így ez nem a súlyos eset, és a legtöbb esetben Deno nélkül is
jól működik. Ezért található a **Deno útvonala:** mező a *Beállítások ▸
Hálózat ▸ YouTube ▸ Letöltés és lejátszás* alatt, nem pedig egy általános
YouTube-beállításként. A yt-dlp több JS futtatókörnyezetet is támogat; a
Deno az, amelyet alapértelmezés szerint keres.

**A Deno telepítése:**

1. Kövesd az operációs rendszeredhez tartozó hivatalos telepítési
   útmutatót a [docs.deno.com](https://docs.deno.com/runtime/getting_started/installation/)
   oldalon (egy telepítőszkript, vagy egy csomagkezelő, például
   winget/scoop/Homebrew/apt, a platformtól függően).
2. Győződj meg róla, hogy a `deno` végrehajtható fájl bekerül a
   rendszer PATH változójába — a fenti telepítők ezt általában
   automatikusan elvégzik. Windows alatt ügyelj arra, hogy a `deno`-t
   szerezd be, ne a `denort`-ot (egy másik, kapcsolódó, de itt nem
   működő program).
3. Ha inkább nem szeretnéd módosítani a PATH-ot, hagyd változatlanul,
   és illeszd be helyette a teljes útvonalát a **Deno útvonala:**
   mezőbe (*Beállítások ▸ Hálózat ▸ YouTube ▸ Letöltés és lejátszás*).
4. Telepítés után indítsd újra a Vivace-ot (vagy egyszerűen próbáld
   újra a letöltést).

**Ne feledd:**

- Ez a **yt-dlp**, nem közvetlenül a Vivace függősége — a Vivace csak
  külső folyamatként futtatja a yt-dlp-t, és soha nem hívja meg magát a
  Denót.
- A yt-dlp-nek egy kellően friss Deno-verzióra van szüksége (a jelen
  írás idején 2.3.0 vagy újabb). Ha a letöltések a telepítés után is
  csökkentett minőséget mutatnak, vagy formátumhibát adnak, ellenőrizd a
  `deno --version` kimenetét, és frissítsd, ha régebbi.
- Ez a követelmény a YouTube/yt-dlp oldalán történt változásokból ered,
  nem a Vivace-ból — ugyanez a **Deno útvonala:** mező pontosan ezért
  létezik, és nincs szükség további beállításra, ha maga a Deno
  telepítve van és elérhető.

## Bittérkép-feliratok simítása

A *Beállítások ▸ Feliratok ▸ Bittérkép-feliratok* lapon található egy
**Simítás:** beállítás (0–3, alapértelmezett érték 1) a szöveg helyett
képként megjelenő feliratokhoz -- DVD-részkép-, PGS- és DVB-sávok. Ez
kiterjed mind egy valódi DVD-lemez saját feliratára, mind egy ugyanilyen
típusú, közönséges videofájlba ágyazott feliratsávra (pl. egy .mp4
fájlra `dvd_subtitle` kodekű sávval). Ezek a formátumok előre renderelt
bittérkép-képek, amelyeket a forrás készítésekor natív, normál
felbontásban (SD) égettek bele -- széleik foltosnak tűnhetnek, ha modern
ablakmérethez nagyítják őket. A Vivace enyhe elmosással simíthatja ezeket
az éleket:

- **0** — kikapcsolva; az eredeti feliratbittérképet pontosan úgy
  jeleníti meg, ahogyan készült.
- **1** (alapértelmezett) — a legdurvább éleket simítja, miközben a
  szöveg fényereje gyakorlatilag teljes marad.
- **2** / **3** — fokozatosan erősebb elmosás.

Ez a beállítás csak a bittérkép-feliratokra van hatással — nincs
hatással a Vivace saját külső feliratrenderelőjére (SRT/VTT/ASS), sem a
közönséges szöveges feliratsávokra, amelyek mindkettő más renderelési
útvonalat használnak.
