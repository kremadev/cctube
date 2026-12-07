<p align="center">
	<img src="assets/logo.svg" alt="CCTube">
</p>

<p align="center">
	A YouTube client written in C. No ads, no Shorts in your feed, no browser.
</p>

<p align="center">
	<img src="https://img.shields.io/badge/license-GPL--3.0-blue" alt="License">
	<img src="https://img.shields.io/badge/language-C-555555" alt="Language">
	<img src="https://img.shields.io/badge/GTK-4-4A86CF" alt="GTK">
	<img src="https://img.shields.io/badge/platform-Linux%20%7C%20Windows-lightgrey" alt="Platform">
	<img src="https://img.shields.io/badge/ads-none-brightgreen" alt="No Ads">
	<br>
	<img src="https://img.shields.io/github/stars/kremadev/cctube?style=flat" alt="Stars">
	<img src="https://img.shields.io/github/last-commit/kremadev/cctube" alt="Last commit">
	<img src="https://img.shields.io/github/languages/code-size/kremadev/cctube" alt="Code size">
	<img src="https://img.shields.io/github/commit-activity/w/kremadev/cctube" alt="Commits">
	<img src="https://img.shields.io/github/issues/kremadev/cctube" alt="Issues">
</p>

> [!WARNING]
> CCTube is in early development. Things will break, change and move around.

## What is CCTube?

CCTube is a YouTube client made in C. C is a great language for optimization and speed. The client will have no ads, background playing, downloading videos as .mp4 and more, for free.

## Why are you tormenting yourself by making it?

Because I saw another YouTube client called StreamTube that was made in Rust. No offense or anything like that, but I thought it would be a fun idea, and it would be really fun to torture myself by working with Windows.

## Features

- [x] Search
- [x] Download video + audio, up to 4K
- [x] Linux and Windows builds
- [x] Native GTK4 interface
- [ ] Video player
- [ ] Subscriptions feed, no Google account needed
- [ ] No Shorts in your feed, ever (they get their own page)
- [ ] SponsorBlock
- [ ] Return YouTube Dislike

## Difference between the website

CCTube strips out ads, is a lot faster, is open to suggestions and is open source ([contact me](mailto:krema@kremadev.de)).

|                | CCTube   | YouTube website |
|----------------|----------|-----------------|
| Ads            | ❌       | ✅              |
| Shorts in feed | ❌       | ✅              |
| Open source    | ✅       | ❌              |
| Language       | C / XML  | JS / HTML       |
| RAM            | ~30 MB   | 500+ MB         |

## Building

<details>
<summary>Linux (Arch)</summary>

```
sudo pacman -S gtk4 curl
make lrun
```

</details>

<details>
<summary>Windows (cross-compiled from Linux)</summary>

```
sudo pacman -S mingw-w64-gcc
make lwrun
```

The first Windows build downloads GTK4 for Windows by itself. `lwrun` runs it through Wine.

</details>

> [!TIP]
> Requires GCC 15 or newer, because CCTube uses C23's `#embed` to bake its UI and CSS into the binary.

## Credits

CCTube stands on the shoulders of [GTK](https://gtk.org), [libcurl](https://curl.se), [yyjson](https://github.com/ibireme/yyjson), [mpv](https://mpv.io) and [yt-dlp](https://github.com/yt-dlp/yt-dlp).

## AI use

AI was used in this project for the .xml and .css, which are a pain to make since I don't know XML or CSS, so it would be a lot harder.

## License

[GPL-3.0](LICENSE)

---

<sub>CCTube is not affiliated with or endorsed by YouTube or Google.</sub>
