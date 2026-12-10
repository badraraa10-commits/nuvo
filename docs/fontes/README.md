# Fontes distribuídas no Nuvio

O texto da interface usa os pesos Light, Regular, Medium, Semibold e Bold reais da SF Pro Display, conforme o estilo de cada elemento. As legendas usam SF Pro Display Semibold; quando o negrito é solicitado, o renderizador usa a face Bold real. O texto nativo é rasterizado como uma linha completa, sem tracking artificial, para preservar o kerning e o shaping dos glifos como na composição de legendas. IDs de famílias antigas continuam aceitos, mas apontam para SF Pro.

Os caminhos legados `JetBrainsMonoNL-Regular.ttf`, `DroidSansFallback-Subset.ttf`, `NotoNaskhArabic-{Regular,Subset,Bold}.ttf`, `NotoSansArabic-*-Subset.ttf`, `NotoSansThai-Regular.ttf`, `NuvioArabicFallback-Bold.ttf` e `NuvioCjkFallback-Subset.ttf` contêm aliases SF Pro pelo peso (Regular ou Bold). Os TTF originais que cobrem escritas fora do cmap SF Pro permanecem sob nomes explícitos `Nuvio*Fallback*` e são usados apenas como fallback de glifos, nunca como família de tipografia geral.

O pipeline Android copia a pasta inteira de fontes; os demais pipelines nativos e WebAssembly também incluem as fontes necessárias ao app. As licenças das fontes de reserva acompanham os respectivos arquivos.

## Empacotamento

Os pipelines existentes incluem a pasta `deploy/app/fonts` no pacote nativo e no preload WebAssembly. As licenças devem acompanhar os arquivos de fonte. A inclusão dos arquivos no repositório não comprova instalação nem comportamento na TV.

## Fonte CJK embarcada (japonês e chinês)

A SF Pro Display não tem kana nem hanzi. `text.c` manda a linha para uma fonte de reserva quando falta qualquer caractere nela; na LG e no Mac a reserva vem do sistema, e no WASM da Samsung não existe fonte de sistema nenhuma. Por isso o pacote leva `NuvioCjkGlyphFallback-Subset.ttf`.

- Origem: Droid Sans Fallback 2.54, copyright Google 2006, Apache License 2.0 (o texto está em `NuvioCjkFallback-LICENSE.txt`). Foi lida de `/usr/share/fonts/DroidSansFallback.ttf` de uma LG C9.
- Modificada: subconjunto de 7.943 caracteres (ASCII, Latin-1, pontuação, kana, GB2312 nível 1, JIS X 0208 nível 1, Big5 de uso corrente e tudo o que as tabelas ja/zhcn/zhtw usam), sem hinting. Um subconjunto só dos textos da interface teria 0,34 MB; este tem 1,2 MB porque títulos e sinopses do TMDB em chinês ou japonês também aparecem com a interface em outro idioma.
- Negrito árabe (#335): `NuvioArabicGlyphFallback-Bold.ttf` inteiro (OFL, mesma licença), usado pelo SDL_ttf e pelo libass quando presente; sem ele, árabe Naskh fica sem a face Bold real.
- Regerar: `python3 tools/fonte-cjk.py /tmp/DroidSansFallback.ttf` (precisa de fontTools).
- Quem usa: só a reserva CJK, depois das fontes de sistema (`LG_Display_JP`, `DroidSansFallback`, `LG_Display-Regular`, `LG_Display_HK-Regular`; no Mac Hiragino/STHeiti). `tools/idiomas.py` confere que o que as tabelas ja/zh usam existe nela.
- Ver o que o WASM desenha, no Mac: `NUVIO_SEM_RESERVA_DE_SISTEMA=1 bash tests/idioma_shot.sh /tmp/x 27,28,29`.

| Arquivo | Bytes | SHA-256 |
|---|---:|---|
| `NuvioCjkGlyphFallback-Subset.ttf` | 1226652 | `7f4ff9c7ad1d4dd471e2f24ab27bc48b09d9dec0329a22b524f6664062eb7bc2` |

## Fonte árabe embarcada

Arabic UI prefers bundled **Noto Sans Arabic 2.009**, before TV system Naskh fonts. Both Regular and real Bold faces are subsetted; shaping/bidi still uses `src/bidi.c` presentation forms (#335, #205).

- Source: https://github.com/notofonts/noto-fonts/tree/main/hinted/ttf/NotoSansArabic (The Noto Project Authors, SIL OFL 1.1; `NotoSansArabic-OFL.txt`).
- Subsets keep Arabic U+0600–06FF, U+0750–077F, U+08A0–08FF, presentation forms U+FB50–FDFF/U+FE70–FEFF, spaces and available punctuation/digits. No hinting or layout tables; no HarfBuzz dependency.
- Regenerate: `python3 tools/fonte-arabe.py /path/NotoSansArabic-Regular.ttf /path/NotoSansArabic-Bold.ttf` (fontTools required); outputs are `NuvioArabicSansFallback-Regular-Subset.ttf` and `NuvioArabicSansFallback-Bold-Subset.ttf`.
- Naskh Regular/Bold remain for libass subtitles as `NuvioNaskhFallback-Regular.ttf` and `NuvioArabicGlyphFallback-Bold.ttf`. The Naskh subset remains a UI fallback and libass recovery asset as `NuvioNaskhFallback-Subset.ttf`.
- Android copies `deploy/app/fonts/*`; webOS copies `deploy/app`; Tizen `.wgt` preloads `deploy/app/fonts@/app/fonts` (also split font data); `.tpk` copies `deploy/app/fonts` into `res/fonts`. All include both Sans faces and OFL without filename lists.
- Selection/real Bold regression: `bash tests/text_arabe_negrito.sh`. Arabic Home/Settings: `bash tests/arabe_ui_shot.sh /Volumes/ExternalSSD/tmp/rev/arabe-fonte-png/after`.
- Sans assets plus OFL add 165,033 bytes uncompressed. Android stores `.ttf` without compression (`androidResources.noCompress`); ZIP font entries plus compressed OFL add about 163,075 bytes before APK alignment/signing (estimate, not a rebuilt APK).

| Arquivo | Bytes | SHA-256 |
|---|---:|---|
| `NuvioNaskhFallback-Subset.ttf` (fallback) | 90372 | `a43af24c9307d838d89593fc86342ab024973ffa0d7f71bac76849afe2ce5675` |
