#!/usr/bin/env python3
"""Import and rasterize the SF Symbols used by the app."""
import argparse
import os
import pathlib
import subprocess
import tempfile
import zipfile

ROOT = pathlib.Path(__file__).resolve().parent.parent
ICONS = ROOT / "deploy/app/art/icones"
SOURCES = ICONS / "sf-symbols"
BRAND_MARKS = {"dts", "marca_dolby"}
OSD_TIGHT = {"osd_audio", "osd_subtitles", "osd_sources"}

SYMBOLS = {
    "aj": {
        "activity": "waveform.path.ecg", "alarm-clock": "alarm",
        "arrow-down": "arrow.down", "arrow-up": "arrow.up",
        "arrow-up-down": "arrow.up.arrow.down", "audio-lines": "waveform",
        "badge-check": "checkmark.seal", "bell": "bell",
        "blend": "circle.lefthalf.filled", "book-open": "book",
        "book-open-text": "text.book.closed", "bookmark": "bookmark",
        "calendar": "calendar", "captions": "captions.bubble",
        "chart-column": "chart.bar", "check": "checkmark",
        "chevron-right": "chevron.right", "chevrons-down": "chevron.down",
        "circle-check": "checkmark.circle", "circle-dot": "circle.dotted",
        "circle-play": "play.circle", "clapperboard": "movieclapper",
        "clock": "clock", "cloud": "cloud", "compass": "safari",
        "corner-up-left": "arrow.uturn.backward", "cpu": "cpu",
        "database": "externaldrive", "delete": "delete.left",
        "download": "arrow.down.to.line", "droplet": "drop",
        "ellipsis": "ellipsis", "eye": "eye", "eye-off": "eye.slash",
        "feather": "leaf", "file-text": "text.document", "film": "film",
        "folders": "folder", "funnel": "line.3.horizontal.decrease",
        "gauge": "gauge.with.dots.needle.67percent", "globe": "globe",
        "hard-drive": "externaldrive", "heart": "heart", "house": "house",
        "image": "photo", "image-plus": "photo.badge.plus",
        "images": "photo.stack", "inbox": "tray", "info": "info.circle",
        "key": "key", "key-round": "key.horizontal", "keyboard": "keyboard",
        "languages": "character.bubble", "layers": "square.3.layers.3d",
        "layout-dashboard": "square.grid.2x2", "layout-list": "list.bullet",
        "library": "books.vertical", "life-buoy": "lifepreserver",
        "link": "link", "link-2-off": "person.crop.circle.badge.xmark",
        "list-ordered": "list.number", "list-video": "list.bullet.rectangle",
        "list-x": "list.bullet", "loader": "progress.indicator",
        "log-in": "rectangle.portrait.and.arrow.right",
        "log-out": "rectangle.portrait.and.arrow.forward", "map": "map",
        "maximize-2": "arrow.up.left.and.arrow.down.right",
        "megaphone": "megaphone", "memory-stick": "memorychip",
        "menu": "line.3.horizontal", "message-square": "message",
        "mic": "microphone", "minus": "minus", "monitor-cog": "display",
        "monitor-play": "play.display", "moon": "moon",
        "mouse-pointer": "cursorarrow", "move-horizontal": "arrow.left.and.right",
        "music": "music.note", "package": "shippingbox",
        "paint-roller": "paintbrush.pointed", "palette": "paintpalette",
        "panel-left": "sidebar.left", "panel-top": "rectangle.split.2x1",
        "pause": "pause", "pencil": "pencil", "picture-in-picture-2": "pip",
        "pipette": "eyedropper", "play": "play.fill", "plug": "powerplug",
        "plus": "plus", "puzzle": "puzzlepiece", "quote": "quote.opening",
        "rotate-ccw-clock": "clock.arrow.trianglehead.counterclockwise.rotate.90",
        "rotate-cw": "arrow.clockwise", "rows-3": "rectangle.split.3x1",
        "scroll-text": "scroll", "search": "magnifyingglass",
        "send": "paperplane", "server": "server.rack",
        "server-crash": "server.rack", "settings-2": "slider.horizontal.3",
        "shield": "shield", "shield-check": "checkmark.shield",
        "shuffle": "shuffle", "sliders-horizontal": "slider.horizontal.3",
        "smartphone": "iphone", "sparkle": "sparkle", "sparkles": "sparkles",
        "spotlight": "flashlight.on.fill", "star": "star",
        "stethoscope": "stethoscope", "sun-dim": "sun.max", "tag": "tag",
        "telescope": "binoculars", "thumbs-up": "hand.thumbsup",
        "triangle-alert": "exclamationmark.triangle", "tv-minimal-play": "play.tv",
        "type": "textformat", "unlink": "person.crop.circle.badge.xmark",
        "user-plus": "person.badge.plus", "user-round": "person",
        "users": "person.2", "volume-2": "speaker.wave.2",
        "wand": "wand.and.sparkles", "wifi": "wifi", "wifi-off": "wifi.slash",
        "x": "xmark", "zap": "bolt",
    },
    "pl": {
        "audio-lines": "speaker.wave.2", "bell": "bell", "bookmark": "bookmark",
        "captions": "captions.bubble", "check": "checkmark",
        "chevron-left": "chevron.left", "chevron-right": "chevron.right",
        "clapperboard": "movieclapper", "eye": "eye", "eye-off": "eye.slash",
        "film": "film", "info": "info.circle", "layers": "rectangle.stack",
        "list": "list.bullet", "list-video": "list.bullet.rectangle",
        "meh": "face.dashed", "pause-f": "pause.fill", "play-f": "play.fill",
        "osd_audio": "speaker.wave.2", "osd_subtitles": "captions.bubble",
        "osd_sources": "rectangle.stack",
        "ratio": "aspectratio", "rotate-ccw": "arrow.counterclockwise",
        "skip-backward": "forward", "skip-forward": "forward", "star": "star",
        "star-f": "star.fill", "thumbs-down": "hand.thumbsdown",
        "thumbs-up": "hand.thumbsup", "triangle-alert": "exclamationmark.triangle",
        "users": "person.2", "wifi-off": "wifi.slash", "x": "xmark",
    },
    "mt": {
        "agenda": "calendar", "ajustes": "slider.horizontal.3",
        "biblioteca": "books.vertical", "busca": "magnifyingglass",
        "explorar": "sparkles", "guia": "list.bullet", "inicio": "house.fill",
        "perfil": "person.crop.circle",
    },
    "root": {
        "addon": "puzzlepiece", "arte": "photo", "aspecto": "aspectratio",
        "audio": "speaker.wave.2", "avancar": "arrow.right.to.line",
        "check": "checkmark", "episodios": "rectangle.stack",
        "fluxo": "arrow.right", "fontes": "square.stack.3d.up",
        "legenda": "captions.bubble", "lembrete": "alarm",
        "mais": "plus", "menu_agenda": "calendar",
        "menu_guide": "list.bullet", "menu_home": "house.fill",
        "menu_library": "books.vertical", "menu_profile": "person.crop.circle",
        "menu_search": "magnifyingglass", "menu_settings": "gearshape",
        "mus_back": "backward.end.fill", "mus_square": "stop.fill",
        "naovisto": "circle.dashed", "oculto": "eye.slash", "pause": "pause.fill",
        "play": "play.fill", "portal": "icloud", "recomendar": "arrowshape.turn.up.right",
        "sino": "bell.fill", "sino_traco": "bell",
        "trailer": "film", "visto": "eye",
    },
}


def import_sources(zip_path):
    with zipfile.ZipFile(zip_path) as archive:
        members = set(archive.namelist())
        missing = []
        filled = 0
        for symbol in sorted({s for family in SYMBOLS.values() for s in family.values()}):
            member = "symbols/" + symbol + ".svg"
            fill_member = "symbols/" + symbol + ".fill.svg"
            if not symbol.endswith(".fill") and fill_member in members:
                member = fill_member
                filled += 1
            elif member not in members:
                missing.append(member)
                continue
            try:
                data = archive.read(member)
            except KeyError as exc:
                raise SystemExit("cannot read SF Symbol: " + member) from exc
            SOURCES.mkdir(parents=True, exist_ok=True)
            (SOURCES / (symbol + ".svg")).write_bytes(data)
    if missing:
        raise SystemExit("missing symbols in archive:\n" + "\n".join(missing))
    print(f"SF Symbols: imported {filled} filled variants where available")


def render(families):
    for family in families:
        prefix = "" if family == "root" else family + "_"
        found = {p.stem[len(prefix):] for p in ICONS.glob(prefix + "*.png")
                 if family == "root" and not p.stem.startswith(("aj_", "pl_", "mt_"))
                 or family != "root" and p.stem.startswith(prefix)}
        expected = set(SYMBOLS[family])
        if family == "root":
            found -= BRAND_MARKS
        unmapped = found - expected
        missing = expected - found
        if unmapped or missing - (OSD_TIGHT if family == "pl" else set()):
            unmapped = sorted(unmapped)
            missing = sorted(missing - (OSD_TIGHT if family == "pl" else set()))
            raise SystemExit("%s icon map mismatch; unmapped=%s missing=%s" %
                             (family, unmapped, missing))
        for alias, symbol in sorted(SYMBOLS[family].items()):
            source = SOURCES / (symbol + ".svg")
            if not source.is_file():
                raise SystemExit("missing SF Symbol source: " + str(source))
            if family == "root":
                output = ICONS / (alias + ".png")
            else:
                output = ICONS / (family + "_" + alias + ".png")
            flip = ["-flop"] if family == "pl" and alias == "skip-backward" else []
            with tempfile.TemporaryDirectory() as temp:
                mask = os.path.join(temp, "mask.png")
                subprocess.run([
                    "magick", "-background", "none", str(source), *flip,
                    "-resize", "108x108", "-gravity", "center",
                    "-extent", "128x128", "-alpha", "extract", mask,
                ], check=True)
                subprocess.run([
                    "magick", "-size", "128x128", "xc:white", mask,
                    "-alpha", "off", "-compose", "CopyOpacity", "-composite",
                    "-strip", "-define", "png:color-type=6", str(output),
                ], check=True)
                if family == "pl" and alias in OSD_TIGHT:
                    subprocess.run([
                        "magick", str(output), "-trim", "+repage", "-resize",
                        "x118", "-gravity", "center", "-background", "none",
                        "-extent", "160x160", "-strip", str(output),
                    ], check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--family", choices=(*SYMBOLS, "all"), default="all")
    parser.add_argument("--import-zip", metavar="PATH",
                        help="copy the mapped SVGs from the supplied SF Symbols archive")
    args = parser.parse_args()
    if args.import_zip:
        import_sources(args.import_zip)
    families = list(SYMBOLS) if args.family == "all" else [args.family]
    render(families)
    print("SF Symbols rasterized: " + ", ".join(families))


if __name__ == "__main__":
    main()
