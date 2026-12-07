<p align="center">
	<img src="assets/banner.svg" alt="CCTube" width="100%">
</p>

<p align="center">
	<img src="https://img.shields.io/badge/license-GPL--3.0-blue" alt="License">
	<img src="https://img.shields.io/badge/language-C-555555" alt="Language">
	<img src="https://img.shields.io/badge/GTK-4-4A86CF" alt="GTK">
	<img src="https://img.shields.io/badge/platform-Linux%20%7C%20Windows-lightgrey" alt="Platform">
	<img src="https://img.shields.io/github/last-commit/kremadev/cctube" alt="Last commit">
</p>

> [!WARNING]
> Still early. Expect stuff to break.

<p align="center">
	<img src="assets/screenshot.png" alt="CCTube" width="85%">
</p>

## What is CCTube?

A YouTube client made in C. No ads, background playing, downloading videos as .mp4 and more, for free.

## Why are you tormenting yourself by making it?

I saw another YouTube client called StreamTube that was made in Rust. No offense, but I thought it would be fun to make my own in C, and to torture myself by making it work on Windows.

## What works

- search
- downloading video + audio (up to 4K)
- Linux and Windows builds
- the GTK UI (kinda)

## What's next

- search results in the UI
- video player
- subscriptions without a Google account
- Shorts on their own page instead of in your feed

## CCTube vs the website

|             | CCTube  | YouTube website |
|-------------|---------|-----------------|
| Ads         | no      | yes             |
| Open source | yes     | no              |
| Language    | C / XML | JS / HTML       |
| RAM         | ~30 MB  | 500+ MB         |

## Building

You need GCC 15+ (CCTube uses `#embed`).

```sh
sudo pacman -S gtk4 curl
make lrun
```

For Windows (cross-compiled, runs in Wine):

```sh
make lwrun
```

## Credits

[GTK](https://gtk.org), [libcurl](https://curl.se), [yyjson](https://github.com/ibireme/yyjson), [mpv](https://mpv.io), [yt-dlp](https://github.com/yt-dlp/yt-dlp)

## AI use

AI was used for the .xml and .css (and this README), since I don't know XML or CSS and it would be a lot harder.

Questions or ideas: [krema@kremadev.de](mailto:krema@kremadev.de)

<sub>Not affiliated with YouTube or Google. GPL-3.0.</sub>
