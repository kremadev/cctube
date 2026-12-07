<p align="center">
	<img src="assets/banner.svg" alt="CCTube" width="100%">
</p>

<p align="center">
	<a href="#-features"><b>Features</b></a> ·
	<a href="#-cctube-vs-the-website"><b>Comparison</b></a> ·
	<a href="#-building"><b>Building</b></a> ·
	<a href="#-how-it-works"><b>How it works</b></a> ·
	<a href="#-roadmap"><b>Roadmap</b></a>
</p>

<p align="center">
	<img src="https://img.shields.io/badge/license-GPL--3.0-blue?style=for-the-badge" alt="License">
	<img src="https://img.shields.io/badge/C23-555555?style=for-the-badge&logo=c&logoColor=white" alt="C23">
	<img src="https://img.shields.io/badge/GTK-4-4A86CF?style=for-the-badge&logo=gtk&logoColor=white" alt="GTK4">
	<img src="https://img.shields.io/badge/ads-none-brightgreen?style=for-the-badge" alt="No Ads">
	<br>
	<img src="https://img.shields.io/badge/Linux-FCC624?style=flat-square&logo=linux&logoColor=black" alt="Linux">
	<img src="https://img.shields.io/badge/Windows-0078D6?style=flat-square&logo=windows&logoColor=white" alt="Windows">
	<img src="https://img.shields.io/github/stars/kremadev/cctube?style=flat-square" alt="Stars">
	<img src="https://img.shields.io/github/last-commit/kremadev/cctube?style=flat-square" alt="Last commit">
	<img src="https://img.shields.io/github/commit-activity/w/kremadev/cctube?style=flat-square" alt="Commits">
	<img src="https://img.shields.io/github/issues/kremadev/cctube?style=flat-square" alt="Issues">
</p>

> [!WARNING]
> CCTube is in early development. Things will break, change and move around.

<p align="center">
	<img src="assets/screenshot.png" alt="CCTube screenshot" width="85%">
	<br>
	<sub>CCTube right now. Your favourite rickrolls are one search away.</sub>
</p>

## 📺 What is CCTube?

CCTube is a YouTube client made in C. C is a great language for optimization and speed. The client will have no ads, background playing, downloading videos as .mp4 and more, for free.

### Why are you tormenting yourself by making it?

Because I saw another YouTube client called StreamTube that was made in Rust. No offense or anything like that, but I thought it would be a fun idea, and it would be really fun to torture myself by working with Windows.

## ✨ Features

<table>
	<tr>
		<td width="33%" valign="top">
			<h3>🚫 No ads</h3>
			Plays the stream directly, so YouTube's ads never even load. Nothing to block, nothing to break.
		</td>
		<td width="33%" valign="top">
			<h3>⬇️ Downloads</h3>
			Video and audio in any quality, up to 4K, straight from YouTube's servers.
		</td>
		<td width="33%" valign="top">
			<h3>🧘 No Shorts black hole</h3>
			Your feed is videos only. Shorts live on their own page, so you only get drafted if you choose to.
		</td>
	</tr>
	<tr>
		<td width="33%" valign="top">
			<h3>⚡ Native & light</h3>
			A small C binary drawing with GTK4 on your GPU. No browser, no Electron, no JavaScript.
		</td>
		<td width="33%" valign="top">
			<h3>🪟 Cross-platform</h3>
			Linux and Windows from the same code, built with the same Makefile.
		</td>
		<td width="33%" valign="top">
			<h3>🔍 Smart search</h3>
			Start a search with <code>!</code> and paste a link to jump straight to a video.
		</td>
	</tr>
</table>

## ⚔️ CCTube vs the website

CCTube strips out ads, is a lot faster, is open to suggestions and is open source ([contact me](mailto:krema@kremadev.de)).

|                     | CCTube      | YouTube website |
|---------------------|:-----------:|:---------------:|
| Ads                 | ❌          | ✅              |
| Shorts in your feed | ❌          | ✅              |
| Tracking            | ❌          | ✅              |
| Open source         | ✅          | ❌              |
| Downloads           | ✅          | 💸 Premium      |
| Written in          | C / XML     | JS / HTML       |
| RAM                 | ~30 MB      | 500+ MB         |

## 🔨 Building

<details open>
<summary><b>🐧 Linux (Arch)</b></summary>
<br>

```sh
sudo pacman -S gtk4 curl
make lrun
```

</details>

<details>
<summary><b>🪟 Windows (cross-compiled from Linux)</b></summary>
<br>

```sh
sudo pacman -S mingw-w64-gcc
make lwrun
```

The first Windows build downloads GTK4 for Windows by itself. `lwrun` runs it through Wine.

</details>

<details>
<summary><b>📦 All make targets</b></summary>
<br>

| Target | What it does |
|--------|--------------|
| `make` | Build for the current OS |
| `make linux` | Build the Linux binary |
| `make windows` | Cross-compile the Windows `.exe` |
| `make lrun` | Build and run on Linux |
| `make lwrun` | Build for Windows and run in Wine |
| `make clean` | Delete the build folder |
| `make git m="msg"` | Commit and push in one go |

</details>

> [!TIP]
> Requires GCC 15 or newer, because CCTube uses C23's `#embed` to bake its UI and CSS straight into the binary. One file, no assets to ship.

## 🧠 How it works

```mermaid
flowchart LR
	UI["GTK4 UI<br/>(main.ui + main.css)"] --> API["api.c"]
	API -->|libcurl| IT["YouTube InnerTube API"]
	IT -->|JSON| YY["yyjson"]
	YY --> API
	API -->|stream URLs| MPV["mpv"]
	API -->|fallback| YTDLP["yt-dlp"]
```

## 🗺️ Roadmap

- [x] Search
- [x] Download video + audio, up to 4K
- [x] Linux and Windows builds
- [x] Native GTK4 interface
- [ ] Search results in the UI
- [ ] Video player
- [ ] Subscriptions feed, no Google account needed
- [ ] Shorts page
- [ ] SponsorBlock
- [ ] Return YouTube Dislike

## ⭐ Star history

<p align="center">
	<a href="https://star-history.com/#kremadev/cctube&Date">
		<img src="https://api.star-history.com/svg?repos=kremadev/cctube&type=Date" alt="Star history" width="70%">
	</a>
</p>

## 🙏 Credits

CCTube stands on the shoulders of [GTK](https://gtk.org), [libcurl](https://curl.se), [yyjson](https://github.com/ibireme/yyjson), [mpv](https://mpv.io) and [yt-dlp](https://github.com/yt-dlp/yt-dlp).

## 🤖 AI use

AI was used in this project for the .xml and .css, which are a pain to make since I don't know XML or CSS, so it would be a lot harder.

## 📜 License

[GPL-3.0](LICENSE) © 2026 kremadev

---

<p align="center">
	<sub>CCTube is not affiliated with or endorsed by YouTube or Google.</sub>
</p>
