# Handoff: Android 2.0.8, SF Pro e OSD player

Documento de continuidade para outro agente/conta. Atualize este arquivo ao
concluir etapas; marque `[x]` somente quando houver evidência de conclusão.
Não inclua chaves, tokens, senhas nem conteúdo de arquivos de configuração.

## Pedido original (texto do usuário)

> Vreau sa modifici font-urile Inter din aplicatia Nuvio legacy pe care am clonat-o aici /home/rara/.copilot/repos/nuvio-native-legacy/ Attached file: Fonts.zip (/home/rara/.copilot/attachments/c9b0731a-5e5e-40ad-b47b-b01bc2375763-Fonts.zip) Attached file: symbols.zip (/home/rara/.copilot/attachments/2a8f7327-b167-4329-8032-256f356fd130-symbols.zip) in functie de grosimea fiecarui font cu SF Pro Display Light/Regular/Semibold/Bold din Fonts.zip si vreau sa inlocuiesti si fiecare simbol din aplicatie echivalent cu simbolurile din "symbols.zip". De asemenea, pentru subtitrari vreau sa folosim font-ul SF Pro Semibold, iar la optiunea cu "umbra" pentru subtitrari sa aplici umbra la fel cum sunt subtitrarile la netflix, pentru ca umbra din aplicatia asta e prea solida, vreau sa adaugi un fade la umbra, si sa o faci cam 50% vizibila. Si vreau sa modificam si ui-ul videoplayer-ului sa arate la fel ca cel de la AppleTVOS, adica la fel ca cel din "player-osd.jpg". Aici ai si codul sursa https://github.com/iqui27/nuvio-native-legacy /home/rara/Downloads/Fonts.zip /home/rara/Downloads/symbols.zip

Referințele/atașamentele confirmate ulterior de utilizator:

- `Fonts.zip`: `/home/rara/.copilot/attachments/c9b0731a-5e5e-40ad-b47b-b01bc2375763-Fonts.zip` și `/home/rara/Downloads/Fonts.zip`
- `symbols.zip`: `/home/rara/.copilot/attachments/2a8f7327-b167-4329-8032-256f356fd130-symbols.zip` și `/home/rara/Downloads/symbols.zip`
- `player-osd.jpg`: `/home/rara/.copilot/attachments/1c7e2bba-0839-4158-9606-62d5af66f2b5-player-osd.jpg`
- Utilizatorul a confirmat că fișierele existau și erau lizibile; nu cere reatașarea lor înainte să verifici căile de mai sus.

## Cerință suplimentară: toate fonturile UI

> toate fonturile folosite în UI-ul aplicației trebuie înlocuite cu SF Pro, nu doar fonturile Inter. Extinde checklist-ul/changelog-ul să urmărească înlocuirea exhaustivă a fonturilor UI.

Inventarul inițial din `src/text.c` a găsit și familiile UI LG Display, Droid Sans, Montserrat, Roboto, Atkinson Hyperlegible Next și JetBrains Sans, plus JetBrains Mono și Montserrat ExtraLight pentru componente UI specializate. Os pesos da interface usam as faces SF Pro correspondentes; legendas usam SF Pro Display Semibold e usam a face Bold real quando a opção de negrito é ativada. Os estilos preservam tamanho, cor, layout e demais controles. Noto Sans/Naskh Arabic, Noto Sans Thai e Droid Sans Fallback seguem como fallback apenas para glifos e scripts que a SF Pro não cobre.

## Cerința privind build-ul (actualizat la 03/11/2026)

> „Daca ai finalizat toate cerintele, da build aplicatiei si da-mi path-ul unde ai dat build”

Build-ul debug curent a fost reconstruit după implementarea SF Pro-only pentru UI și, ulterior, cu setările backend recuperate din APK-ul original local `Nuvio-2.0.8-android.apk`. APK-ul poate fi instalat ca aplicație debug separată, dar nu este APK-ul release: identificatorul său este `.strictdebug`, motorul P2P lipsește, iar semnarea release autorizată nu a fost folosită. Nu a fost instalat pe TV. Configurația privată este în `local.properties` (ignorat de Git, permisiuni `0600`); nu copia valorile în issue/chat și nu adăuga fișierul în Git.

## Cerința ulterioară: Android / TCL C745 (textul utilizatorului)

> Continue from where you left off. (Apropo, mie imi trebuie modificat pentru versiunea Nuvio-2.0.8-android.apk ca sa pot s-o instalez pe TV TCL C745)

Instrucțiunea de continuare:

> Orientează implementarea și livrabilul către versiunea Android 2.0.8 instalabilă pe televizorul TCL C745: inspectează proiectul/configurația Android, confirmă dacă sursa/worktree-ul corespunde versiunii 2.0.8 și dacă poate produce APK; implementează/build-uiește dacă e posibil, păstrează suportul Android TV/ARM potrivit și raportează clar unde se află APK-ul sau ce blocaj rămâne. Nu modifica APK-ul binar direct fără sursă verificabilă; dacă build-ul nu e posibil, identifică pașii/dependințele concrete. Continuă și finalizează task-ul pe cât posibil.

## Checklist și stare

### Fonturi, simboluri, subtitrări și player

- [x] Înlocuite fonturile Inter cu SF Pro Display Light, Regular, Semibold și Bold; fonturile Inter vechi scoase din pachet.
- [x] La cererea explicită de a înlocui toate fonturile aplicației cu SF Pro după greutate, toate familiile UI legacy și numele de fișiere solicitate sunt aliasate pe SF Pro Light/Regular/Semibold/Bold. Fonturile originale cu glife ausentes foram renomeados `Nuvio*Fallback*` e continuam carregados pelo seletor de escrita; os aliases SF Pro nunca são usados como fallback de glifos.
- [x] Os fallbacks CJK, Naskh, Arabic Sans e Thai agora têm nomes explícitos (`NuvioCjkGlyphFallback-Subset.ttf`, `NuvioNaskhFallback-*`, `NuvioArabicSansFallback-*`, `NuvioArabicGlyphFallback-Bold.ttf`, `NuvioThaiFallback-Regular.ttf`). Código, geradores, cobertura de idiomas e testes apontam para esses arquivos reais; os nomes Noto/Nuvio pedidos contêm SF Pro Regular ou Bold.
- [x] APK-ul Android debug final a fost reconstruit pentru `arm64-v8a` și `armeabi-v7a`, instalat cu `adb install -r` fără ștergerea datelor și verificat să conțină SF Pro, aliasurile cerute și fallback-urile reale de script. SHA-256 după aliasarea tuturor fonturilor indicate: `c6d416e9a0a882838dfe85cb947bb4ce4bdbabb8e810f9094b41b311a0ce7852`; cale: `build/android/Nuvio-2.0.8-android-debug.apk`.
- [x] `NotoNaskhArabic-Bold.ttf` și celelalte fișiere de rezervă solicitate conțin bytes SF Pro corespunzători grosimii. Fonturile originale pentru arabă/CJK/thai au fost păstrate separat sub nume explicite de fallback, iar selecția și descărcarea libass folosesc numele reale noi.
- [x] Build-ul Android și `TMPDIR=/tmp bash tests/armazenamento.sh` au trecut. Testele SDL de fonturi nu au putut fi rulate pe acest host: SDL2_ttf/SDL2_image development packages lipsesc; `tests/text_familias.sh` încearcă și o opțiune Apple `-framework` pe Linux. Nu s-a făcut validare vizuală pe televizor.
- [x] Fixată întreaga interfață și toate subtitrările pe SF Pro Display: selectorul UI oferă doar SF Pro, iar valorile vechi/importate nu schimbă fontul desenat.
- [x] Stilurile istorice mono și ceasul folosesc greutățile SF Pro; randarea importată pentru familia UI a fost dezactivată, păstrând IDs/API legacy fără a ocoli familia fixă.
- [x] Păstrate fonturile reale Arabic/Thai și Droid Sans CJK cu nume explicite pentru caractere pe care SF Pro nu le conține; acestea sunt fallback-uri de glife, nu familii UI selectabile.
- [x] Textos da interface usam os arquivos SF Pro de peso correspondente; legendas usam SF Pro Display Semibold, com Bold real quando solicitado. Nenhum peso é simulado artificialmente.
- [x] Umbra subtitrărilor ASS este centrată și blurată, fără decalaj (`Shadow=0`, `Outline=1`, `Blur=1.5`), cu alfa de ~60% (`OutlineColour`/`BackColour` alpha 102); regression test verifică transparența și resetarea celorlalte stiluri.
- [x] Importate 146 de pictograme SF Symbols și regenerate PNG-urile mapate.
- [x] OSD atualizat: controles VOD em Play/Pause, Next Episode, Audio, Subtitles, Source; Recommended e Up Next mantêm os fluxos existentes. Info agora abre uma ficha de tela cheia, sem pausar o vídeo, com sinopse do episódio atual em séries e do filme em filmes.
- [x] Down percorre os três níveis solicitados: controles com Play/Pause selecionado, progressbar e rodapé Info/Recommended/Up Next. A regressão foi atualizada; a execução da suíte do player ainda requer adaptação do comando de teste para Linux.
- [x] Progressbar sem knob: somente a ponta direita do progresso preenchido é plana; a esquerda é arredondada. No OSD, a barra fica 25% mais alta em repouso e 50% em foco.
- [x] A sombra SRT/VTT saiu da cópia sólida deslocada e agora usa um halo centrado em camadas com fade, cerca de 60% de opacidade acumulada; a rota ASS mantém blur centrado e alfa reduzido.
- [x] Up Next păstrează episoadele anterioare și focalizează/poziționează episodul curent la deschidere.
- [x] Filtrarea tagurilor ASS inline care suprascriu stilul de umbră verificată în `tests/pr536_fixes.sh`; testul izolat `tests/plrui_osd_alfa.c` trece pentru progres.
- [ ] Ícones, OSD e sombra ainda não foram verificados durante reprodução real. O APK inclui os PNGs do player e o emulador os extrai em `files/res/art/icones`; a causa visual relatada não foi confirmada sem abrir um vídeo autenticado.
- [x] `git diff --check` trece; build-ul Android debug compilează nucleul C pentru ambele ABI-uri și a fost reconstruit cu SF Pro.
- [x] `tests/plrui_osd_alfa.c` passa, incluindo a barra OSD +25% em repouso / +50% em foco; `tests/pr536_fixes.sh` passa para cor, alfa, blur e reset ASS. `tests/gif.sh` também passa (com warning preexistente de variável possivelmente não inicializada no próprio teste).
- [ ] `tests/player.sh` e `tests/text_familias.sh` usam caminhos e flags de macOS (`/opt/homebrew` e `-framework OpenGL`), por isso não rodam neste host Linux sem adaptar o harness e disponibilizar SDL2_ttf/SDL2_image.
- [x] Instalată și deschisă versiunea debug configurată pe emulatorul Android Studio `emulator-5554` (Android TV API 34). Captura reală de ecran arată titlul loginului și QR-ul; fișierele SF Pro Bold și Regular extrase din aplicație au hash identic cu fonturile sursă.
- [x] Reinstalat și pornit APK-ul după fixul global pentru fonturile ASS; captura actuală arată ecranul QR de login.
- [x] Diagnostic tipografic pe ecranul de login: titlul este `TXT_TITULO1` la 76 px, mapat intenționat la `PESO_BOLD` / SF Pro Display Bold (OS/2 weight 700); textul normal folosește SF Pro Regular. Nu s-a observat fallback la Roboto pentru textul latin.

### Cerința curentă: loading și rafinamente OSD

- [x] Loading-ul VOD folosește artwork-ul disponibil ca fundal gaussian blurat (copia mică `gfx_desfocado`), cu voal întunecat și GIF-ul transparent `loading.gif` la 100,8 px, centrat. Dacă artwork-ul lipsește, fundalul rămâne negru. După primul cadru, overlay-ul se menține 2 secunde și face fade-out în 500 ms.
- [x] OSD: bara măsoară 14,4 px în repaus și 18 px în focus. Controalele circulare au 81,12 px, simbolurile 53,04 px; Play/Pause și Next Episode au simboluri de 45,08 px. Timpii sunt 23 px și mai aproape de bară; filele sunt coborâte cu 15%, iar pilulele lor sunt centrate pe text și păstrează ținta mărită cu 25%.
- [x] Titlul serialului este 28 px, iar titlul episodului 53 px; ambele rămân în ordinea serial apoi episod.
- [x] Timpul din overlay-ul Paused este poziționat imediat deasupra barei, în funcție de înălțimea reală a textului.
- [x] Umbra subtitrărilor native este amplificată cu 50%, păstrând halo-ul centrat; ASS folosește alpha inversat 26 (~90% opacitate) și blur-ul existent.
- [x] Rândul Info / Recommended / Up Next pornește cu marginea capsulei Info aliniată la marginea barei; capsulele sunt permanent vizibile cu materialul glass folosit de butoanele OSD. Față de varianta precedentă sunt cu 10% mai late și cu 10% mai înalte; spațiul dintre ele este redus cu 10%, iar hover-ul adaugă alb la 50%.
- [x] Timpurile de sub bară folosesc 80% alpha; timpul mobil dispare la progres de 95% sau mai mult. Umplerea OSD este albă la 50%, iar la capăt are un reper vertical alb la 90%, cu aceeași înălțime ca bara și lățime de 3,24 px.
- [x] Generatorul OSD folosește `forward.fill`, `speaker.wave.2.fill` și `rectangle.stack.fill` pentru next episode, audio și surse video; pictograma de subtitrări rămâne neschimbată. Importul completează variantele `.fill` disponibile din arhivă.
- [x] Cercurile/simbolurile de control OSD din dreapta au crescut cu 10%; rândul este aliniat la partea de sus a titlului serialului. Spațierea dintre Info / Recommended / Up Next a mai scăzut cu 10%.
- [x] Loader-ul GIF este desenat cu `GFX_ARTE`, care păstrează canalul alpha al texturii; `GFX_CARD` ignora alpha-ul texturii și producea dreptunghiul negru vizibil pe loaderul transparent.
- [x] În fișa Info manuală se ascunde kicker-ul „Informații”, timpul și progressbar-ul. Logo-ul crește cu 15%; episode line (S1E4), meta/notă și descrierea cresc aproximativ 13–15%; fallback-ul fără logo crește la 64 px. Nota și descrierea păstrează selecția de fonturi/format existentă.
- [x] `tests/plrui_osd_alfa.sh`, `python3 tests/pausao_ratings.py`, `tests/pr536_fixes.sh` și `git diff --check` au trecut. `tests/interface_font.sh` nu a rulat pe acest host din lipsa headerelor SDL2_image/SDL2_ttf.
- [x] APK-ul Android debug pentru 2.0.8 a fost reconstruit cu ambele ABI-uri (`arm64-v8a`, `armeabi-v7a`) și verificat că include GIF-ul transparent și pictogramele OSD actualizate; instalarea și pornirea în emulator au reușit.
- [ ] Playerul/loading și fișa Info nu au fost inspectate vizual după aceste ultime ajustări, deoarece emulatorul a rămas pe ecranul de autentificare; nu s-a interacționat cu loginul și nu s-a redat un VOD.
- [x] APK debug rezultat: `build/android/Nuvio-2.0.8-android-debug.apk` (SHA-256 `5d96b6d069b1831a2fea2090a7cd687f3776af3263a8e130a9daa3a6daab7b00`, 85,799,653 bytes). Pachetul este `.strictdebug`, fără semnare release autorizată; buildul local este fără motorul P2P și nu actualizează APK-ul release de pe TCL.

### Refinements OSD, loading și pauză

- [x] Loader-ul nou `deploy/app/art/marcas/loading.gif` (200×200, cu transparență) înlocuiește `css-loader.gif` la deschiderea VOD și animația de buffering; ambele sunt desenate cu `GFX_ARTE`, păstrând alpha-ul GIF-ului.
- [x] Titlul episodului OSD trece de la 53 la 58 px (~+9,4%), iar titlul de film fără logo de la 56 la 62 px (~+10,7%). Butoanele din dreapta se deplasează încă 2,5% din diametrul de bază; simbolul Next Episode crește încă 10%.
- [x] Timpurile sunt repoziționate în spațiul dintre bara de progres și rândul de jos. Hover-ul butoanelor de sus și al capsulelor de jos folosește alb opac; cercurile în repaus folosesc alfa redusă (42%). Materialul/conturul glass al barei primește cu 10% mai puțină opacitate.
- [x] În cardul Paused, logo-ul crește de la 1,35× la 1,485×, iar spațiul kicker–logo scade cu 10%, coborând ușor textul „You're watching” și apropiindu-l de logo.
- [x] Cât timp playerul este deschis, inclusiv în pauză, protecția de esmaecer intern a aplicației este dezactivată; în restul aplicației se păstrează setarea existentă.
- [x] Umbra subtitrărilor native primește încă 20% intensitate. Pentru ASS, alfa inversă a umbrei se schimbă de la 26 la 20 (~90% la ~92% opacitate), păstrând blur-ul centrat.
- [x] Fundalul insulei de ceas folosește 85% din alpha-ul anterior. Tratamentul glass existent se păstrează; blur-ul real nu poate eșantiona video-ul Android, deoarece imaginea video este un plan hardware separat.
- [x] Au trecut `tests/plrui_osd_alfa.sh`, `tests/pr536_fixes.sh`, `python3 tests/pausao_ratings.py`, `tests/gif.sh` și `git diff --check`. `tests/gif.sh` raportează doar warning-ul preexistent `seq may be used uninitialized`.
- [x] Build Android debug reușit pentru ambele ABI-uri și instalat/pornit pe emulatorul `emulator-5554`; captura arată ecranul de login fără crash. Nu s-a autentificat și nu s-a redat un VOD, deci playerul, loaderul și cardul Paused nu au putut fi inspectate vizual.
- [x] APK curent: `build/android/Nuvio-2.0.8-android-debug.apk`, SHA-256 `259690e9f1b0d2f6c815acefd29070c76f8ee4548877dbcbb669bebb3209b46c`, 85,800,210 bytes; semnătura APK v2 validă. Pachet `.strictdebug`, fără cheie release și fără motor P2P.

### Refinements Paused, timing și loading1

- [x] Subtitrările overlay (inclusiv secundare/ASS bitmap) nu mai sunt desenate cât timp pauza a fost cerută de utilizator; descrierea din cardul Paused rămâne neacoperită.
- [x] Timpii OSD au fost ridicați de sub bară de la 40 px la aproximativ 26,5 px; timpul din dreapta este deplasat la stânga cu 3% din lățimea barei. Filele de jos își păstrează poziția verticală.
- [x] Progresul OSD a crescut la 60% alb (de la 35%); opacitatea conturului glass și reperul vertical rămân neschimbate.
- [x] GIF-ul `loading1.gif` (358×357, cu transparență) înlocuiește asset-ul anterior în opening/loading și buffering; dimensiunea desenată a scăzut de la 100,8 px la 75,6 px. Întregul loading screen face fade-in în 300 ms, apoi păstrează fade-out-ul existent de 500 ms.
- [x] Rândul de butoane din dreapta a fost coborât încă 5% din diametru față de poziția deja ajustată.
- [x] Au trecut `tests/plrui_osd_alfa.sh`, `tests/pr536_fixes.sh`, `python3 tests/pausao_ratings.py`, `tests/gif.sh` și `git diff --check`; build-ul Android debug pentru ambele ABI-uri a reușit, iar APK-ul a fost instalat/pornit în emulator. Captura rămâne pe login, fără testarea unui VOD.
- [x] APK curent: `build/android/Nuvio-2.0.8-android-debug.apk`, SHA-256 `0b6aca3e9cd1fd55d8e89d41a01f7bd6ce2236c3fbef9d63d84aa9146108e7a5`, 85,801,005 bytes; semnătura APK v2 validă. Pachet `.strictdebug`, fără cheie release și fără motor P2P.
- [ ] Verificarea vizuală pe TCL C745 nu a fost făcută. Verificările ASS/fonturi, traduceri și generator de pictograme menționate în sesiunile anterioare preced schimbarea UI SF Pro-only.

### Android 2.0.8 / TCL

- [x] Sursa este versiunea `2.0.8` (`deploy/app/appinfo.json`, `versionCode 20008`); checkout-ul este `v2.0.8-404-g7cac4f25d-dirty` (modificări locale prezente).
- [x] Configurația proiectului include Android TV/Leanback, ecran tactil opțional și ABI-urile `arm64-v8a` + `armeabi-v7a`; minSdk 24, targetSdk 35.
- [x] NDK-ul cerut `27.2.12479018` a fost instalat în `$HOME/Android/Sdk/ndk/27.2.12479018`.
- [x] `tools/android/deps.sh` a încheiat cu `OK`; a compilat și verificat curl, libjpeg și libwebp pentru ambele ABI-uri.
- [x] Build-ul APK debug 2.0.8 (`tools/android.sh --debug-only`, SDK local, Rust MKV dezactivat) a reușit. Prima încercare cu JBR-ul incomplet s-a oprit pentru că lipsea `jlink`; retry-ul cu `/opt/android-studio/jbr` a trecut. Nu au fost folosite chei de release.
- [x] Build-ul Android curent include fonturile UI SF Pro-only și modificările OSD.
- [x] Verificat APK-ul curent: `versionCode=20008`, `versionName=2.0.8-strictdebug`, `minSdk=24`, `targetSdk=35`, package `space.nuvio.nativelegacy.strictdebug`; include ABI-urile `arm64-v8a` și `armeabi-v7a`. Verificarea build-ului a confirmat alinierea ELF de 16 KB pentru bibliotecile arm64.
- [x] APK debug reconstruído com as correções de Info, navegação, sombras, barra, persistência de sessão e diagnóstico sem tokens: `build/android/Nuvio-2.0.8-android-debug.apk` (74,983,243 bytes), SHA-256 `5d29287f79187d888436f81a6de4322eeb976ec8a11baec70dc31430957d19e7`. Caminho absoluto: `/home/rara/.copilot/copilot-worktrees/nuvio-native-legacy/badraraa8-commits-didactic-fiesta/build/android/Nuvio-2.0.8-android-debug.apk`.
- [x] Semnătura APK-ului debug a fost verificată: APK Signature Scheme v2, un semnatar.
- [x] Configurația serverului a fost recuperată din APK-ul original al utilizatorului și salvată numai local în `local.properties`; build-ul debug curent folosește aceste setări.
- [ ] Cheia/configurația de semnare release nu a fost verificată/folosită. Nu folosi fișiere de cheie doar deduse din nume; fără cheia autorizată și configurația corectă nu se poate produce în siguranță APK-ul release care actualizează instalarea existentă.
- [x] A APK atualizada foi instalada e iniciada no emulador `emulator-5554` sem apagar dados; a tela QR Nuvio/login aparece e não houve crash. O APK contém os quatro pesos SF Pro e os ícones do OSD. Não foi possível testar o player sem autenticação e reprodução.
- [ ] APK-ul nu a fost instalat pe TCL C745. Identificatorul `.strictdebug` îl face o aplicație separată, nu actualizare peste release.
- [ ] Build-ul de pe worktree modificat nu este o release oficială/publicată.
- [ ] Motorul P2P nu a fost inclus: scriptul a raportat `DESLIGADO` fiindcă nu a găsit sursa/configurarea motorului.
- [x] Build-ul final include schimbarea extinsă „toate fonturile UI și subtitrările SF Pro”; este un build debug rezultat din acest worktree modificat, nu un release oficial/publicat.
- [x] Comparat APK-ul original din Downloads: versiunea `2.0.8`, package `space.nuvio.nativelegacy`, include endpointul Nuvio, baza de login TV și o cheie client `anon` în ambele ABI-uri. Configurația a fost copiată local, fără a afișa cheia.
- [x] Rebuild debug după configurarea backend-ului reușit; verificat că endpointul Nuvio, login base și cheia client sunt incluse în `libmain.so` pentru `arm64-v8a` și `armeabi-v7a`. `local.properties` este ignorat de Git și are permisiunea `0600`.
- [x] APK-ul final a fost verificat cu `aapt` și `apksigner`: `versionCode=20008`, `versionName=2.0.8-strictdebug`, `minSdk=24`, `targetSdk=35`, package `space.nuvio.nativelegacy.strictdebug`, ABI `arm64-v8a` + `armeabi-v7a`, semnătură APK v2 validă.
- [x] Comparat APK-ul original anexat (`/home/rara/Downloads/Nuvio-2.0.8-android.apk`, SHA-256 `9daac78f85a42ef6c39dd0db681778593328d27a8142c71232e7cd12d0dc1df3`) cu APK-ul debug. Originalul folosește package `space.nuvio.nativelegacy`; debug-ul folosește `space.nuvio.nativelegacy.strictdebug`, deci Android ține sesiuni și directoare private separate.
- [x] Inspecția statică a APK-ului original arată că `NuvioActivity.prepararAmbiente()` setează `NUVIO_DADOS` la `getFilesDir()/dados`, iar `onStop()` trimite checkpoint SDL și scrie doar `despedida.txt`; nu există persistență de token în SharedPreferences sau un logout special în lifecycle-ul Java. `libmain.so` original conține același flux nativ `sessao.txt`, restaurarea la pornire și ștergerea la logout/refresh respins. Nu a fost găsit un mecanism suplimentar de persistență adăugat de dezvoltator în APK-ul original.
- [x] Ambele APK-uri au `allowBackup=false`; Force stop nu ar trebui să șteargă fișierele private ale aplicației. APK-ul original și varianta debug nu își pot partaja `sessao.txt` din cauza identităților de pachet diferite.

### Persistența contului Nuvio

- [x] Verificată implementarea locală: loginul și tokenurile reînnoite sunt scrise atomic în `files/dados/sessao.txt`; erorile de scriere au diagnostic fără tokenuri. La pornire, un JWT valid este restaurat; o respingere reală 4xx a refreshului șterge sesiunea, iar erorile de transport/5xx o păstrează.
- [x] `sessao.txt` este acum sincronizat pe disc (`fsync` al fișierului temporar și al directorului după rename), la fel ca progresul, pentru a păstra atât tokenul curent, cât și rotația refresh-tokenului la închiderea bruscă a procesului.
- [x] Cauză de cod identificată pentru un caz posibil de delogare: `gravarTokensL()` schimba tokenurile din memorie înainte de a verifica rezultatul salvării, iar loginurile QR/e-mail marcau starea ca autentificată chiar și când `dados_gravar()` eșua. Acum salvarea reușită precedă schimbarea tokenurilor din memorie; o scriere eșuată nu mai este raportată ca login reușit. Salvarea atomică lasă fișierul anterior neatins când eșuează înainte de rename; nu avem loguri care să dovedească faptul că acest defect s-a produs în testul utilizatorului.
- [x] `tests/sessao_corrida.sh`, `TMPDIR=/tmp tests/sessao_fora.sh` și `TMPDIR=/tmp tests/sessao_parcial.sh` au trecut; includ eșec injectat la salvarea loginului e-mail, a sesiunii anonime pentru QR și la persistarea rotației refresh-tokenului. Sunt teste cu server/token mock și nu confirmă o sesiune reală pe contul/aparatul utilizatorului.
- [x] Emulatorul actual nu este autentificat: ecranul este loginul QR, iar în `files/dados` există doar `despedida.txt`, fără `sessao.txt`. Instalarea/restartul de aici nu poate reproduce deconectarea contului utilizatorului.
- [x] Continuarea verificării statice/live nu a identificat altă ștergere automată: `sessao.txt` este eliminat numai la logout explicit, refresh refuzat de server (4xx) sau sesiune invalidă/trunchiată la pornire. Pe emulator este instalat doar `space.nuvio.nativelegacy.strictdebug`; `files/dados` conține doar `despedida.txt`, iar `cache/logs` este gol. Nu există astfel evenimente de login/refresh care să indice care dintre ramuri a produs delogarea.
- [x] APK-ul cu remedierea a fost reconstruit, verificat cu `aapt`/`apksigner` (pachet `.strictdebug`, v2 validă) și instalat prin `adb install -r`, fără ștergerea datelor. Build-ul este debug, fără cheie de release și fără motor P2P.
- [x] După adăugarea diagnosticului sigur pentru etapa I/O și `errno`, testele `TMPDIR=/tmp bash tests/armazenamento.sh`, `bash tests/sessao_parcial.sh` și `git diff --check` au trecut. Pentru compatibilitate cu `-Werror`, au fost mărite doar limitele bufferelor de temporar și de linie din `src/dados.c`, precum și bufferul de cale din testul de stocare.
- [x] Testele `TMPDIR=/tmp bash tests/armazenamento.sh`, `bash tests/sessao_parcial.sh` și `git diff --check` au trecut după remedierea diagnostică. Build-ul debug diagnostic a fost reconstruit pentru `arm64-v8a` și `armeabi-v7a`, verificările ABI/ELF de 16 KB au trecut și a fost instalat cu `adb install -r` pe `emulator-5554` fără ștergerea datelor. Pachet: `space.nuvio.nativelegacy.strictdebug`, versiune `2.0.8-strictdebug`. SHA-256: `1783255d5fa191c2b02eff234cff83986c33edb5e8833d8fc561938c9d698ca3`; cale: `build/android/Nuvio-2.0.8-android-debug.apk`.
- [x] `dados_gravar` raporta eșec dacă `fsync` pe director era refuzat de filesystem, chiar după ce conținutul sesiunii fusese sincronizat și fișierul temporar mutat atomic la `sessao.txt`. Pe filesystem-urile Android care nu suportă `fsync` pentru directoare (`EINVAL`, `ENOTSUP`/`EOPNOTSUPP`), salvarea completă a fișierului nu mai este tratată ca eșec; erorile reale precum `EIO` rămân raportate. S-a adăugat test pentru lista erorilor tolerate.
- [ ] Nu a fost inițiată autentificarea după această instalare și nu a fost făcut retestul interactiv Force stop/restart. Proba neutră anterioară a reușit `fsync` pe director în emulator, deci nu există dovadă că acest fallback este cauza exactă a capturii utilizatorului; remedierea previne doar eșecul pe filesystem-uri Android unde operația nu este suportată.
- [x] Logurile disting acum autentificarea/scrierea reușită, lipsa fișierului la pornire, restaurarea, eșecul scrierii și refresh-ul respins cu status HTTP; nu înregistrează tokenuri sau ID-ul contului.
- [ ] Utilizatorul a raportat că s-a autentificat în emulator și a dat Force stop, dar aplicația a revenit la login. În verificarea făcută imediat după raport, `files/dados/sessao.txt` lipsea; logcat-ul disponibil nu conține evenimente de login/persistare corespunzătoare acelui test, deci nu se poate determina dacă autentificarea s-a făcut în altă instanță sau dacă tokenul a fost eliminat după o respingere 4xx. Nu afirma că problema este rezolvată.
- [x] APK-ul diagnostic actual a fost reinstalat fără ștergerea datelor și verificat în emulator. Aplicația a fost oprită după ce am observat că deschiderea ecranului de login poate porni automat fluxul QR; `sessao.txt` lipsește. Nu am citit și nu voi folosi credențiale sau tokenuri.
- [ ] Retestul interactiv cu autentificare în APK-ul de diagnostic și Force stop/restart nu a fost efectuat. La login trebuie să apară `[sessao] credenciais persistidas`; după repornire, `[sessao] sessao restaurada`. Dacă apare `[sessao] renovacao recusada (HTTP N)`, autentificarea a fost respinsă de server; dacă apare `arquivo ... ausente`, salvarea loginului nu a avut loc.
- [x] După instalarea APK-ului diagnostic, utilizatorul a raportat mesajul “Couldn't do that now” atât la login e-mail/parolă, cât și la generarea QR. Nu s-au cerut noi încercări de autentificare. Mesajul generic a fost introdus în modificarea diagnostică pentru răspuns 2xx cu token invalid sau eșec la scrierea `sessao.txt`; prin urmare, indică ramura comună de validare/persistență după răspunsul serverului, dar nu distinge cele două cauze. Logcat-ul disponibil nu conține un status HTTP de autentificare, iar `sessao.txt` lipsește.
- [x] Codul diagnostic diferențiază acum în logcat un răspuns 2xx fără JWT valid de eșecul scrierii, fără a înregistra tokenuri. Un refresh 2xx cu token invalid păstrează tokenul/sesiunea anterioară în loc să o șteargă. Mock-ul acoperă explicit acest caz; testele `sessao_corrida.sh`, `sessao_parcial.sh` și `sessao_email.sh` trec. Acest lucru nu identifică retroactiv care ramură a produs mesajul din build-ul anterior.
- [x] Verificarea Authorization din sesiunea anterioară a fost corectată: vizualizatoarele de cod au mascat formatterul sensibil ca `******`; în octeții sursei acesta este `Authorization: Bearer %s`. Testul `sessao_email.sh` confirmă cererea cu `Bearer anon-falsa`, iar `rede.c` transmite antetul primit. Nu există dovezi că acest antet a cauzat mesajul de login.
- [x] În încercarea automată de pornire a buildului actual, nu a apărut fișierul de sesiune și logcat-ul filtrat nu a arătat markere `[sessao]`/`[login]`. Aplicația a fost oprită pentru a evita noi cereri QR; nu pot confirma dacă o cerere de rețea automată a fost emisă înainte de oprire. Marker-ele de auth sunt acum la începutul textului (`[AUTH_RESPONSE_INVALID HTTP N]` sau `[SESSION_SAVE_FAILED]`), ca să rămână vizibile chiar dacă UI-ul îl taie; testele verifică ordinea și marker-ele nu conțin credențiale.
- [x] Rebuild-ul debug de după diagnosticul diferențiat a trecut: ambele ABI-uri Android, validarea APK-ului/alinierea ELF și semnătura v2. APK: `space.nuvio.nativelegacy.strictdebug`, `2.0.8-strictdebug`, `minSdk=24`, `targetSdk=35`. A fost instalat cu `adb install -r` fără ștergerea datelor, iar Activity-ul existent a primit intentul de pornire. Nu s-a făcut login și nici retestul Force stop/restart.
- [x] După raportul repetat, codul auth pentru login, QR și headers este identic cu tagul sursă `v2.0.8`; URL Supabase, anon key și baza TV din `local.properties` corespund exact valorilor din APK-ul original în ambele ABI-uri, fără a le afișa. Health-ul Supabase cu cheia publică a răspuns HTTP 200; `/auth/v1/settings` a răspuns HTTP 200 și `disable_signup=false`. Aceste teste nu trimit e-mail/parolă și nu confirmă autentificarea unui cont.
- [x] `files/dados` și `cache/logs` există și sunt writable pentru pachetul debug. Pe emulatorul x86, sub același sandbox de aplicație și ABI de 32 de biți, o probă neutră a repetat secvența durabilă: `fflush` + `fsync` fișier, `rename`, apoi `fsync` director; a reușit și fișierul a fost șters. Asta exclude lipsa suportului pentru `fsync` pe director în sandbox, dar nu confirmă că `dados_gravar` a fost apelat cu succes în timpul loginului și nici nu validează `sessao.txt` real.
- [x] Auditate rutele Android de POST: ramura Java (`HttpURLConnection`) citește întregul flux de răspuns cu `readBytes()`; JNI scoate doar prefixul intern de 8 octeți (status + Retry-After) și copiază restul corpului în bufferul C, fără plafon sau tăiere. Ramura libcurl folosește un buffer dinamic. Nu s-a identificat o trunchiere comună care să explice un răspuns 2xx fără JWT; fără corpul/statusul structural al unei cereri reale, nu există bază pentru a schimba parserul.
- [x] Screenshot-ul nou arată explicit `[SESSION_SAVE_FAILED]` la login; asta confirmă că răspunsul auth a ajuns la pasul persistării locale și `dados_gravar("sessao.txt", ...)` a întors 0, nu ramura de răspuns auth invalid. A fost adăugat diagnostic sigur pe ecran și în log pentru etapa I/O (`path`, `open`, `write`, `flush`, `fsync-file`, `close`, `rename`, `open-directory`, `fsync-directory`) și `errno`; nu include cale, corp, e-mail sau token. Cauza exactă din încercarea deja făcută nu este recuperabilă din screenshot.
- [x] APK-ul diagnostic cu marker-ele la începutul mesajului a fost reconstruit, semnat și verificat (v2, un semnatar), instalat cu `adb install -r` fără ștergerea datelor; pachetul instalat este `space.nuvio.nativelegacy.strictdebug`, versiunea `2.0.8-strictdebug`. Comanda automată `monkey` nu a găsit o activitate de categorie launcher; Package Manager a rezolvat activitatea `NuvioActivity`. Nu s-a încercat loginul real.
- [x] Testele `sessao_parcial.sh`, `sessao_corrida.sh`, `sessao_fora.sh` și `sessao_email.sh` au trecut. `sessao_fora.sh`/`sessao_email.sh` au fost rulate cu `TMPDIR=/tmp`, deoarece variabila moștenită indica un volum absent (`/Volumes/ExternalSSD/tmp`).
- [x] Ecranul de eroare tăia textul pe o singură linie cu lățime fixă; marker-ele anterioare, plasate la final, puteau să nu fie vizibile. Acum apar la începutul mesajului pentru QR și login e-mail. Modificarea îmbunătățește diagnosticul, dar nu repară prin ea însăși răspunsul serviciului și nu confirmă o eroare de scriere.
- [x] Verificată configurația build-ului fără a afișa valori: URL Supabase, anon key și baza login TV sunt definite local și încorporate în `libmain.so` pentru `arm64-v8a` și `armeabi-v7a`. Nu există `art/nuvem.txt` în sursa sau assets Android care să suprascrie configurația.
- [x] Verificare de reachability fără credențiale: baza login TV a răspuns HTTP 200; ruta `/auth/v1/health` a răspuns HTTP 401 la cerere fără API key. Acest 401 nu demonstrează o defecțiune a autentificării; endpointul poate cere cheia aplicației. Nu a fost trimisă nicio cheie sau dată de cont în aceste verificări.
- [ ] Nu există suficiente dovezi pentru a concluziona dacă răspunsul auth 2xx era invalid sau dacă scrierea locală a eșuat. Testele cu mock pentru ambele ramuri trec; serviciul de autentificare și Force stop/restart pe o sesiune reală nu au fost validate end-to-end.

## Pași următori pentru agentul care preia

1. Para a verificação final do player, autentique-se no emulador com a própria conta, inicie um filme e um episódio e teste Info/Recommended/Up Next, foco Down nas três etapas, ícones e sombra. Não solicite nem salve senha/token.
2. A instalação e verificação visual no TCL C745 não foram feitas; o APK debug é um app separado `.strictdebug`, não atualiza o release instalado. É necessária a chave autorizada para atualizar sobre o APK oficial.
3. O comando de player regression deve ser adaptado ao host Linux e às dependências SDL disponíveis antes de declarar esse teste automatizado como aprovado.
4. Se P2P for necessário, forneça a fonte/configuração suportada do motor e reconstrua.
5. Não publique nada no GitHub.

## Cerința curentă: Paused, subtitrări și Up Next

- [x] Bara OSD și bara Paused folosesc același helper: track glass cu materialul OSD, progres alb la 35%, contur glass pe progres și reper vertical la 80% cu lățimea 3,08 px.
- [x] Butoanele OSD din dreapta au fost coborâte cu 7% din diametru; simbolul Next Episode a crescut cu 25%. Spațierea dintre Info / Recommended / Up Next a mai scăzut cu 10%.
- [x] Cardul Paused arată anul · gen · durată, mărește logo-ul cu 35% și mărește episodul, metadatele și descrierea cu aproximativ 20%; nota IMDb nu mai este afișată.
- [x] Subtitrările native și ASS nu mai aplică italic sintetic/taguri italic. Umbra nativă crește 30% în rază și 40% în alfa; ASS mărește outline/blur și folosește alpha maxim opac, centrat.
- [x] Up Next păstrează toate episoadele din sezon, inclusiv cele anterioare celui redat, dar pornește cu focusul și scrollul la episodul curent. Capsulelor sezonului li s-a eliminat numărul de episoade.
- [x] Meniul Up Next este lățit și elementele sale principale scalate cu 20%; lista ocupă spațiul disponibil până aproape de baza ecranului și păstrează derularea când catalogul depășește viewportul.
- [x] Au trecut `tests/plrui_osd_alfa.sh`, `tests/pausao_ratings.py`, `tests/pr536_fixes.sh`, `tests/episodiosdup.sh` și `git diff --check`.
- [x] APK-ul Android debug 2.0.8 a fost reconstruit pentru `arm64-v8a` și `armeabi-v7a`, instalat și pornit în emulatorul `emulator-5554`; Activity-ul este în prim-plan pe ecranul de login. Nu s-a autentificat și nu s-a modificat fluxul de login.
- [ ] Playerul, cardul Paused și meniul Up Next nu au putut fi inspectate vizual în emulator fără autentificare și redarea unui episod.
- [ ] `tests/animacoes205.sh` și `tests/player_eof_episodios.sh` nu rulează pe acest host Linux: harness-urile trimit flag-ul macOS `-framework`.
- [x] APK: `/home/rara/.copilot/copilot-worktrees/nuvio-native-legacy/badraraa8-commits-didactic-fiesta/build/android/Nuvio-2.0.8-android-debug.apk`, 85.800.736 bytes, SHA-256 `3c218990fc87f11118e514651cd4db19fee6ee7dc2d2a2e522c51300af72e24f`. Package `space.nuvio.nativelegacy.strictdebug`, `versionName=2.0.8-strictdebug`, semnătură APK v2 validă; fără P2P și fără cheie de release.

### Iterația OSD / blur Up Next

- [x] Umplerea albă a progressbar-ului OSD a fost redusă de la 60% la 40%; reperul vertical și conturul glass păstrează valorile cerute anterior.
- [x] Timpul rămas a fost mutat cu 2% din lățimea barei spre dreapta (offset-ul de la -3% la -1%).
- [x] Butoanele OSD non-touch din dreapta au fost coborâte încă 5% din diametrul de bază. Conturul glass a fost întărit cu `gfx_vidro_borda`; discurile touch folosesc același contur prin helperul partajat.
- [x] Fundalul foii Up Next folosește copia Gaussian blurată a artwork-ului titlului (același `gfx_desfocado()` ca loading); folosește posterul dacă backdrop-ul lipsește/nu e încă disponibil. Imaginea este decupată „cover” numai în conturul rotunjit al foii, are alfa 70% și este întunecată cu 50%.
- [x] Blurul Up Next nu capturează cadrul video și nu schimbă suprafața Media3; imaginea video din afara foii și suportul HDR rămân neatinse. Fără artwork/blur disponibil se păstrează materialul glass inițial.
- [ ] Foaia Up Next cu alfa 70% / întunecare 50% nu a fost verificată vizual după ultimul update; instalarea a oprit aplicația și nu am relansat-o.
- [x] Au trecut `bash tests/plrui_osd_alfa.sh`, `bash tests/episodiosdup.sh` și `git diff --check`.
- [x] APK-ul Android debug a fost reconstruit pentru `arm64-v8a` și `armeabi-v7a`, verificat (semnătură v2) și instalat cu `adb install -r` pe `emulator-5554` fără ștergerea datelor.
- [x] APK: `/home/rara/.copilot/copilot-worktrees/nuvio-native-legacy/badraraa8-commits-didactic-fiesta/build/android/Nuvio-2.0.8-android-debug.apk`, 85.801.213 bytes, SHA-256 `b7efaa8c56d2557549bd604b9931942eadec423976cdf7b8ecf0b720940eaf30`. Package `space.nuvio.nativelegacy.strictdebug`, `versionName=2.0.8-strictdebug`; semnătura v2 validă, fără P2P și fără cheia de release. Instalată cu succes pe `emulator-5554` la 17:06.
- [x] Testul cu The Sarah Jane Adventures 1080p a închis întregul AVD. Logcat-ul arată Media3 pornind `c2.goldfish.h264.decoder` pentru fluxul AVC 1918×1080; Android Studio raportează QEMU `exit code 139 (SIGSEGV)`, iar core dump-ul host confirmă `SEGV_MAPERR` în `libcuda.so` → `cuMemcpy2D_v2` → `media_cuda_utils_nv12_updater` → `gfxstream::FrameBuffer::updateYUVTextures` → `MediaCudaVideoHelper::HandlePictureDisplay` → `libnvcuvid.so` / `MediaH264DecoderGeneric`. Aplicația originală produce același crash conform utilizatorului; aceasta indică un blocaj extern al acceleratorului video NVIDIA CUDA/NVDEC al Android Emulator 36.5.11, nu un bug al Nuvio. Utilizatorul a cerut să nu mai investigăm sau să încercăm să reparăm problema. Playerul rămâne neverificat vizual în emulator.
- [x] Verificările de cod pentru UI (`tests/episodiosdup.sh`, `tests/plrui_osd_alfa.sh`, `tests/pr536_fixes.sh`, `python3 tests/pausao_ratings.py`, `tests/gif.sh`) au trecut. `tests/gif.sh` păstrează warning-ul preexistent despre `seq` posibil neinițializat; nu afectează rezultatul.
- [x] APK-ul debug a fost reconstruit/verificat după testele UI și reinstalat acum pe `emulator-5554` cu `adb install -r`, apoi lansat. Gradle a reușit pentru ABI-urile Android ARM; verificările APK și semnătura v2 au trecut. `versionCode=20008`, `versionName=2.0.8-strictdebug`, 85.801.213 bytes, SHA-256 `b7efaa8c56d2557549bd604b9931942eadec423976cdf7b8ecf0b720940eaf30`, la `build/android/Nuvio-2.0.8-android-debug.apk`. Artefactul are același hash ca APK-ul deja construit, deci rebuild-ul nu a schimbat conținutul binar; este un APK debug separat, fără semnare release autorizată și fără motor P2P.

### Ajustări OSD / Paused / Up Next

- [x] Cardul Paused nu mai rezervă spațiu și nu mai desenează kickerul „Você está assistindo”.
- [x] Artwork-ul static blurat din Up Next este desenat la alfa complet, fără voalul negru; fallback-ul backdrop → poster și geometria rotunjită se păstrează. Titlul foii, ceasul și „termina às” sunt alb la 70%.
- [x] Discurile butoanelor OSD din dreapta și pilulele Info / Recommended / Up Next folosesc un material de sticlă mai pronunțat, cu densitate și contur glossy crescute.
- [x] Umplerea progressbar-ului OSD este redusă la 25%; conturul alb glossy este mărit separat la 30%, iar reperul de poziție rămâne neschimbat.
- [x] Testele vizate `tests/plrui_osd_alfa.sh`, `tests/episodiosdup.sh`, `tests/pr536_fixes.sh`, `python3 tests/pausao_ratings.py` și `git diff --check` au trecut.
- [x] APK-ul Android debug a fost reconstruit pentru `arm64-v8a` și `armeabi-v7a`, instalat cu `adb install -r`, iar `NuvioActivity` a primit intentul de pornire (era deja instanța din prim-plan). APK-ul a fost verificat cu `apksigner` (un semnatar), iar metadata confirmă pachetul `.strictdebug`, `versionCode=20008`, `versionName=2.0.8-strictdebug`, `minSdk=24`, `targetSdk=35`. Fișierul `build/android/Nuvio-2.0.8-android-debug.apk` are 85.801.120 bytes și SHA-256 `7af0aa6892950a36629ba83983367dea8e687fd2f8185b96a898f4f394656f1e`.
- [ ] Nu s-a autentificat și nu s-a deschis un VOD pentru verificare vizuală. Nu este planificată reluarea testului de conținut care închide emulatorul; crashul QEMU rămâne blocaj extern confirmat și în aplicația originală.
