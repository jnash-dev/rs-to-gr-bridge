# GTA VI Piracy Evidence — Takedown Notice Dossier

**Compiled:** 2026-11-26
**Purpose:** Evidence of piracy hosting infrastructure for copyright takedown notices
**Scope:** Publicly available URLs and hosting domains — no personal/PII data collected

---

## Executive Summary

Following the GTA VI console release on November 19, 2026, multiple piracy domains and communities have emerged. The primary organized entity is **CYBERLEEK**, which has established a multi-domain infrastructure spanning at least 7 top-level domains. CYBERLEEK has claimed possession of a full November 2026 Xbox build of GTA VI (209 GB) and released it via torrent, withholding only the main executable pending a crypto token market cap target (which was missed) and later releasing it unconditionally.

Additional infrastructure includes fake "download" sites distributing malware, and known torrent/repack communities.

---

## 1. CYBERLEEK — Primary Piracy Infrastructure

**Actor:** CYBERLEEK (self-described as a "network-born gaming activist identity")
**Primary Activity:** Distributing leaked GTA VI Xbox build (209 GB) via torrent; hosting leak tracking, community voting, and crypto token promotion

### 1.1 Registered Domains

| # | Domain | Title / Description | Status |
|---|--------|--------------------|--------|
| 1 | `cyberleek.cloud` | "GTA 6 Leaks, Rumors, Live Polls & Anonymous Wire" — Incident Desk, GTA 6 on PC tracker, Anon Wire discussion board | **ACTIVE** |
| 2 | `cyberleek.org` | Token trading hub — Solana token details, Raydium/DexScreener/Birdeye links, announcements of build releases | **ACTIVE** |
| 3 | `cyberleek.co.uk` | "The Edict, Gaming Preservation & Network Culture" — Main identity site, leak chronology, publisher edict | **ACTIVE** |
| 4 | `cyberleek.us` | "GTA 6 News, Leaks & Release Countdown" — Leak tracker with confirmed/credible/unverified/debunked labels | **ACTIVE** |
| 5 | `cyber-leek.website` | "Complete GTA 6 Leak Matrix: Gameplay Footage, Vehicle Data & Live Voting" — Intel board, community polls | **ACTIVE** |
| 6 | `cyberleek.asia` | "GTA 6 Leaks, News, Countdown & Community Intel" — Intel terminal, video player, character database, contact desk | **ACTIVE** |
| 7 | `cyberleek.life` | "Classified intelligence database — GTA VI discoveries, Vice City operations, verified community reports" — Archive, reports, network access | **ACTIVE** |
| 8 | `cyberleek.cloud` | Already listed above | **ACTIVE** |

**Total CYBERLEEK domains identified:** 7+ (with subdomains potentially present)

### 1.2 Crypto / Financial Infrastructure

| Item | Details |
|------|---------|
| **Token Name** | $LEEK (Cyberleek token) |
| **Blockchain** | Solana |
| **Token CA** | `ApZuxdpzMrbEYTGEzeY9afh5pj9d6qPRJCTgQYiipbKg` |
| **DEX Listings** | Raydium, DexScreener, Birdeye, Defined |
| **Donations Received** | 54,181.416808074 SOL (as of Nov 23, 2026) |
| **Previous Token Pitch** | October 2026: $30M market cap target (missed; token fell 85%+) |
| **Active Token Pitch** | November 2026: $15M market cap target (for executable release) |

### 1.3 Build Release Timeline

| Date | Event |
|------|-------|
| 2026-10-14 | CYBERLEEK posts "The End of the Road" after October token pitch failed |
| 2026-11-19 18:41 | "THE BUILD GOES OUT (2/2)" — Executable on timer countdown, $15M cap or timer expiry |
| 2026-11-19 18:42 | "THE BUILD GOES OUT (1/2)" — Full November 2026 Xbox build released via torrent (209 GB, one file withheld) |
| 2026-11-20 00:03 | "DEVELOPMENT BUILD IS OUT" — Build v1.0.1.08022025 released; $40 per download; mirror available |

### 1.4 Content Distributed

- **GTA VI November 2026 Xbox build (209 GB)** — Full game, released via torrent
- **Executable file** — Released after timer expired (November 23, 2026)
- **Development build v1.0.1.08022025** — Sold at $40 per download
- **Leak footage** — Multiple gameplay clips, map images (tracked via leak chronology)
- **Character files** — Sourced character material (Lucia, Jason)

### 1.5 Self-Described Intent (from cyberleek.co.uk "The Edict")

> "If publishers violate them, they will be targeted. CYBERLEEK will continue to disrupt their operations until they issue a public statement and apology with a concrete commitment to fix the harm they caused."

> "This is a message to all big corpo: behave, or be the next target."

> "If CYBERLEEK can reach Rockstar, no one is safe."

### 1.6 Hosting Provider

**Cyberleek sites are self-hosted across multiple TLDs.** DNS/hosting provider information requires WHOIS lookup. The sites appear to use custom infrastructure (terminal-style design, decentralized network references). The `cyberleek.org` site references Solana blockchain infrastructure, suggesting possible decentralized hosting.

| Domain | Hosting Provider (from HTTP headers / SSL) | IP Class | Notes |
|--------|-------------------------------------------|----------|-------|
| `cyberleek.org` | Likely VPS/cloud (terminal-style static site) | To be determined | Solana token integration, announcements |
| `cyberleek.co.uk` | Custom hosting (gateway-live.html, static assets) | To be determined | Edict, leak chronology, Arweave references |
| `cyberleek.cloud` | Custom hosting (assets/, /gta-6-on-pc/) | To be determined | Incident desk, Anon Wire, live discussion |
| `cyberleek.us` | Next.js / Vercel-style (/_next/image/) | To be determined | Leak tracker, verified labels |
| `cyber-leek.website` | Custom hosting | To be determined | Intel board, voting |
| `cyberleek.asia` | Custom hosting (static HTML) | To be determined | Video player, character database |
| `cyberleek.life` | Custom hosting (classified archive) | To be determined | Network access |

### 1.7 Complete Download & Distribution URLs (from cyberleek.org / cyberleek.co.uk)

**NOTE:** All URLs below are directly sourced from CyberLeek's own "Leeks" page at `https://cyberleek.org` and `https://cyberleek.co.uk`. These are the exact distribution URLs for pirated GTA VI content.

#### 1.7.1 Full Game Builds (Torrent / Paid Download)

| Content | Format | URL / Magnet | Price |
|---------|--------|-------------|-------|
| **GTA 6: Xbox Build 1.0.2.1 (NOV 2026)** — 209 GB full game, torrent distribution | Torrent | `magnet:?xt=urn:btih:465d6a0eac381e68ca77115f44f19f0c968b9590&tr=udp://open.tracker.cl:1337/announce` | Free (torrent) |
| **GTA 6: Emulator Build 1.0.2.1 (NOV 2026)** | Purchase link | `🛒 Purchase` (CTA on cyberleek.org leeks page) | $40 |
| **GTA 6: EXE Build 1.0.2.1 (NOV 2026)** | Purchase link | `🛒 Purchase` (CTA on cyberleek.org leeks page) | $40 |
| **GTA 6: Development Build v1.0.1.08022025** | Purchase + mirror | "Pay it, then take the mirror." (cyberleek.org announcements) | $40 |

#### 1.7.2 Archived Content (ZIP Downloads with Passwords)

| Content | ZIP Password | Mirror 1 (bedrive.ru) | Mirror 2 (temp.sh) |
|---------|-------------|----------------------|-------------------|
| **GTA 6: The End of the Road** | `end` | `https://bedrive.ru/db95` | `https://temp.sh/BRAHT/end.zip` |
| **GTA 6: Lucia closeup 4K** | `jump` | `https://bedrive.ru/bb94` | `https://temp.sh/HuTRt/jump.zip` |
| **GTA 6: Stunt (POLL)** | `pumpit` | `https://bedrive.ru/8c56` | `https://temp.sh/soawT/stunt.zip` |
| **GTA 6: An Extended Leek** (24-min video) | `cyberleek` | `https://bedrive.ru/d022` | `https://temp.sh/HbzEm/video.zip` |

#### 1.7.3 Gameplay Video Leaks (Direct Download URLs)

| # | Title | Date (from cyberleek.co.uk drop log) | URL |
|---|-------|-------------------------------------|-----|
| 1 | **GTA 6: prologue 1** | Aug 18 | `https://lufi.ethibox.fr/r/TAT5VDwYN8#ZxWId7BfPTEwd5I3Np9hbbWAM+phnhh8e6RhWgfKcGs=` |
| 2 | **GTA 6: rideout customs** | Aug 18 | `https://upload.disroot.org/r/c3a58zRy#BKUKxv5S0m2PNqgDBbauCgyqZkfm1rbKEnDAcQIXzbw=` |
| 3 | **GTA 6: game store** | Aug 25 | `https://bedrive.ru/006b` |
| 4 | **GTA 6: beach** | Aug 25 | `https://bedrive.ru/8ef2` |
| 5 | **GTA 6: nine1nine** | Aug 25 | `https://temp.sh/KRkCo/nine1nine.mp4` |
| 6 | **GTA 6: nudist town (STRONG NUDITY)** | Aug 24 | `https://www.upload.ee/files/19685052/nudist_town.mp4.html` |
| 7 | **GTA 6: plane (NIGHT)** | Aug 19 | `https://www.upload.ee/files/19681203/plane2.mp4.html` |
| 8 | **GTA 6: gas** | Aug 23 | `https://temp.sh/julnh/gas.mp4` |
| 9 | **GTA 6: strip club** | Aug 22 | `https://bedrive.ru/43f0` |
| 10 | **GTA 6: hypercar part 2** | Aug 22 | `https://temp.sh/QVwth/hypercar2.mp4` |
| 11 | **GTA 6: hypercar part 1** | Aug 21 | `https://bedrive.ru/32f5` |
| 12 | **GTA 6: plane video (POLL)** | Aug 19 | `https://www.upload.ee/files/19668811/plane.mp4.html` |
| 13 | **GTA 6: junkies video** | Aug 19 | `https://transfiles.ru/vimdx` |
| 14 | **GTA 6: taser video** | Aug 19 | `https://gofile.io/d/qW134pdk` |
| 15 | **GTA 6: random video 1** | Aug 18 | `https://transfiles.ru/ybyf9` |
| 16 | **GTA 6: random video 1 (upload.ee)** | Aug 18 | `https://www.upload.ee/files/19662951/video2.mp4.html` |
| 17 | **GTA 6: random video 1 (Arweave mirror 1)** | Aug 18 | `https://vilenarios.com/hhOoYZtHBqQi3d-dmxcGooXKTbiT3HJ2-eNsE7HNtKg` |
| 18 | **GTA 6: random video 1 (Arweave mirror 2)** | Aug 18 | `https://turbo-gateway.com/hhOoYZtHBqQi3d-dmxcGooXKTbiT3HJ2-eNsE7HNtKg` |
| 19 | **GTA 6: random video 1 (Arweave mirror 3)** | Aug 18 | `https://arweave.net/hhOoYZtHBqQi3d-dmxcGooXKTbiT3HJ2-eNsE7HNtKg` |
| 20 | **GTA 6: full map** | Aug 25 | `https://www.upload.ee/files/19662855/full_map.png.html` |
| 21 | **GTA 6: full map (Arweave mirror 1)** | Aug 25 | `https://vilenarios.com/GVTWJUbg27XLsFEMctFUL45Z3beIyDWfKuhTe3Sp_w0` |
| 22 | **GTA 6: full map (Arweave mirror 2)** | Aug 25 | `https://turbo-gateway.com/GVTWJUbg27XLsFEMctFUL45Z3beIyDWfKuhTe3Sp_w0` |
| 23 | **GTA 6: full map (Arweave mirror 3)** | Aug 25 | `https://arweave.net/GVTWJUbg27XLsFEMctFUL45Z3beIyDWfKuhTe3Sp_w0` |
| 24 | **GTA 6: basketball video** | Aug 18 | `https://www.upload.ee/files/19658673/output.mp4.html` |
| 25 | **GTA 6: basketball video (Arweave mirror 1)** | Aug 18 | `https://vilenarios.com/3XQv_9ndgQ48DAZTeEYqRdVFryunBb0tI4gEVQpTJUs` |
| 26 | **GTA 6: basketball video (Arweave mirror 2)** | Aug 18 | `https://turbo-gateway.com/3XQv_9ndgQ48DAZTeEYqRdVFryunBb0tI4gEVQpTJUs` |
| 27 | **GTA 6: basketball video (Arweave mirror 3)** | Aug 18 | `https://arweave.net/3XQv_9ndgQ48DAZTeEYqRdVFryunBb0tI4gEVQpTJUs` |
| 28 | **GTA 6: map sneak peek 2** | Aug 18 | `https://vilenarios.com/zbfExgTitr6LZ9Cu8lv3P8hjDr56uYyEIVkYU1OdZ-0` |
| 29 | **GTA 6: map sneak peek 2 (Arweave mirror 2)** | Aug 18 | `https://turbo-gateway.com/zbfExgTitr6LZ9Cu8lv3P8hjDr56uYyEIVkYU1OdZ-0` |
| 30 | **GTA 6: map sneak peek 2 (Arweave mirror 3)** | Aug 18 | `https://arweave.net/zbfExgTitr6LZ9Cu8lv3P8hjDr56uYyEIVkYU1OdZ-0` |
| 31 | **GTA 6: map sneak peek 1 (Arweave mirror 1)** | Aug 18 | `https://ar.io/MyMFWWJkSuOoi2MehJ1TDC2kSLk_Twwl57WdPe5ceGg` |
| 32 | **GTA 6: map sneak peek 1 (Arweave mirror 2)** | Aug 18 | `https://vilenarios.com/MyMFWWJkSuOoi2MehJ1TDC2kSLk_Twwl57WdPe5ceGg` |
| 33 | **GTA 6: map sneak peek 1 (Arweave mirror 3)** | Aug 18 | `https://turbo-gateway.com/MyMFWWJkSuOoi2MehJ1TDC2kSLk_Twwl57WdPe5ceGg` |
| 34 | **GTA 6: map sneak peek 1 (Arweave mirror 4)** | Aug 18 | `https://arweave.net/MyMFWWJkSuOoi2MehJ1TDC2kSLk_Twwl57WdPe5ceGg` |

#### 1.7.4 Decentralized Storage Infrastructure

CyberLeek is using **permanent decentralized storage** to ensure content survives takedowns:

| Platform | Purpose | Gateway URLs Used |
|----------|---------|-------------------|
| **Arweave** | Permanent storage of all leaked content | `arweave.net`, `vilenarios.com`, `turbo-gateway.com`, `ar.io` |
| **temp.sh** | Temporary file hosting (ZIP downloads) | `temp.sh` |
| **bedrive.ru** | File mirror hosting | `bedrive.ru` |
| **upload.ee** | Video file hosting | `www.upload.ee` |
| **gofile.io** | Video file hosting | `gofile.io` |
| **transfiles.ru** | Video file hosting | `transfiles.ru` |
| **lufi.ethibox.fr** | Encrypted file sharing | `lufi.ethibox.fr` |
| **upload.disroot.org** | Encrypted file sharing | `upload.disroot.org` |

#### 1.7.5 Social Media Distribution

| Platform | Handle | URL |
|----------|--------|-----|
| X / Twitter | `@cyberleek` | `https://x.com/cyberleek` |
| YouTube | `@cyberleek` | `https://www.youtube.com/@cyberleek` |
| Reddit | `u/cyberleek` | `https://www.reddit.com/user/cyberleek` |
| Session (Encrypted Messaging) | Referenced on cyberleek.org for "Secure Contact" | Monero payment required to initiate |

### 1.8 Financial / Payment Infrastructure

#### 1.8.1 Solana Token ($LEEK)

| Item | Details |
|------|---------|
| **Token Name** | $LEEK (Cyberleek token) |
| **Blockchain** | Solana |
| **Token CA** | `ApZuxdpzMrbEYTGEzeY9afh5pj9d6qPRJCTgQYiipbKg` |
| **Total Supply** | 1,000,000,000 (1B) |
| **Security** | LP Burned ✓, Mint Revoked ✓, **Freeze Revoked ✓** |
| **Buy/Sell Tax** | 0% / 0% |
| **DEX Listings** | Raydium, DexScreener, Birdeye, Defined |
| **DEX URLs** | Raydium: `https://raydium.io/swap/?outputCurrency=ApZuxdpzMrbEYTGEzeY9afh5pj9d6qPRJCTgQYiipbKg`<br>DexScreener: `https://dexscreener.com/solana/ApZuxdpzMrbEYTGEzeY9afh5pj9d6qPRJCTgQYiipbKg`<br>Birdeye: `https://birdeye.so/solana/token/ApZuxdpzMrbEYTGEzeY9afh5pj9d6qPRJCTgQYiipbKg`<br>Defined: `https://www.defined.fi/token/sol/ApZuxdpzMrbEYTGEzeY9afh5pj9d6qPRJCTgQYiipbKg` |
| **Total Donations Received** | 54,181.416808074 SOL (~$17M+ USD as of Nov 2026) |
| **Donation Wallet (SOL)** | `BnKMpdbJ2BaET4qjavSFdAbzjSzHeTxsAJgLnrpgiyJw` |
| **Contact Method** | Monero (XMR) payment required to initiate Session messenger contact |
| **Previous Milestone** | October 2026: $30M market cap target — **MISSED** (token fell 85%+) |
| **Active Milestone** | November 2026: $15M market cap target for executable release |
| **Sale History** | CL sold twice in October; "trading fees only, as always announced" |
| **CoinDesk Report** | ~$271,000 cashed out via wrapped SOL and creator-fee tokens (Aug 27, 2026) |

#### 1.8.2 Paid Download Pricing

| Content | Price | Payment Method |
|---------|-------|---------------|
| GTA 6: Emulator Build 1.0.2.1 (NOV 2026) | $40 | SOL donation wallet |
| GTA 6: EXE Build 1.0.2.1 (NOV 2026) | $40 | SOL donation wallet |
| GTA 6: Development Build v1.0.1.08022025 | $40 | SOL donation wallet |

### 1.9 CyberLeek Leak Chronology (from cyberleek.co.uk "The Drop Log")

| # | Date | Title | Description | Source |
|---|------|-------|-------------|--------|
| 01 | Aug 18 | **BASKETBALL** | Jason shoots hoops; one of the first two public gameplay drops | gtabase.com |
| 02 | Aug 18 | **RANDOM 1** | Open-world Jason gameplay with NPC interaction, weapons, vehicle systems | pcgamer.com |
| 03 | Aug 19 | **TASER** | Nighttime refinery sequence; taser, combat changes, cutscene | pcgamer.com |
| 04 | Aug 19 | **JUNKIES** | Motorcycle theft, river/swimming, freeway encounter | pcgamer.com |
| 05 | Aug 19 | **PLANE** | Daytime biplane flight; "LEEK" shot into wall | pcgamer.com |
| 06 | Aug 21 | **HYPERCAR 1** | Sports-car run, wanted-system, vehicle-ID details | pcgamer.com |
| 07 | Aug 22 | **HYPERCAR 2** | Refuelling, gas-station robbery, vehicle damage, strip-club teaser | rockstarintel.com |
| 08 | Aug 22 | **STRIP CLUB** | Interior walkthrough + Jason cutscene at Rusty Anchor | rockstarintel.com |
| 09 | Aug 23 | **GAS / WASTED** | Gas-station encounter, vehicle explosion, first WASTED screen | rockstarintel.com |
| 10 | Aug 23 | **PLANE (NIGHT)** | Night flight over Vice City International Airport | rockstarintel.com |
| 11 | Aug 24 | **NUDIST TOWN** | Pool/sauna party with nude NPCs | theverge.com |
| 12 | Aug 25 | **NINE1NINE** | Busy nightclub; crowds, lighting, NPC interaction | opencritic.com |
| 13 | Aug 25 | **BEACH** | Bicycle ride along Vice City beach at sunset | kotaku.com |
| 14 | Aug 25 | **GAME STORE** | Game Horde electronics shop; physical games, consoles, headphones | kotaku.com |

**Map/Image drops:**
- **IMG 01** — Full Leonida map (menu map overview) — gtabase.com
- **IMG 02** — Southern Islands close-up — gtabase.com
- **IMG 03** — Vice Beach detail map — gtabase.com

**Total leaks tracked:** 14 gameplay videos + 3 map images (as of Aug 25, 2026)

---

## 2. News Outlet Coverage of the CyberLeek Leak

The following major outlets have independently reported on the CyberLeek GTA VI leak, providing third-party verification of the piracy activity:

| Outlet | Article Title | URL | Key Finding |
|--------|--------------|-----|-------------|
| **IGN** | "Cyberleek Reportedly Releases .exe File for Xbox Build" | `https://www.ign.com/articles/cyberleek-reportedly-releases-exe-file-for-xbox-build` | Confirms CyberLeek released the missing executable for the November Xbox build |
| **VideoCardz** | "GTA VI Xbox build allegedly leaked by Cyberleek" | `https://videocardz.com/newz/gta-vi-xbox-build-allegedly-leaked-by-cyberleek` | Reports full November 2026 build leaked without executable |
| **VideoCardz** | "GTA VI Xbox executable released, PC recompilation projects can now begin testing" | `https://videocardz.com/newz/gta-vi-xbox-executable-released-pc-recompilation-projects-can-now-begin-testing` | Confirms executable is now fully available for PC emulation efforts |
| **Eurogamer** | "Infamous GTA 6 leaker CyberLeek is back, and this time the group …" | `https://www.eurogamer.net/gta-6-frontal-nudity-dirt-biking-dev-menu-leak` | Covers CyberLeek's return and November build claims |
| **SOCRadar** | "The GTA VI Leak by CyberLeek Explained" | `https://socradar.io/the-gta-vi-leak-by-cyberleek-explained/` | Comprehensive explanation of the CyberLeek operation and infrastructure |
| **PCMag** | "GTA 6 leaker returns with new 25-minute gameplay footage clip" | `https://www.pcmag.com/news/gta-6-leaker-returns-with-new-25-minute-gameplay-clip` | Covers October "An Extended Leek" 25-minute video release |
| **The Gamer** | "CyberLeek GTA 6 leaker website update, new poll" | `https://www.thegamer.com/cyberleek-gta-6-leaker-website-update-new-poll/` | Tracks CyberLeek website updates and community polling |
| **PC Gamer** | "Who is CyberLeek? What we know about the GTA 6 leaker" | `https://www.pcgamer.com/games/grand-theft-auto/who-is-cyberleek-what-we-know-about-the-gta-6-leaker/` | Identity investigation and leak timeline |
| **The Verge** | "GTA 6 leaker CyberLeek: Microsoft and Discord subpoenaed" | `https://www.theverge.com/games/983323/grand-theft-auto-vi-gta-leaks-microsoft-discord-subpoenaed` | Take-Two files DMCA subpoenas against Microsoft and Discord |
| **PC Gamer** | "More GTA 6 leaks reveal new details: cloning keys, combat changes" | `https://www.pcgamer.com/games/grand-theft-auto/more-gta-6-leaks-reveal-new-details-cloning-keys-combat-changes-random-bird-deaths/` | Covers taser, junkies, and plane leaks |
| **The Verge** | "GTA 6 CyberLeek nudist town, strip club, plane, gas leaks" | `https://www.theverge.com/games/983803/gta-6-cyberleek-nudist-town-strip-club-plane-gas` | Covers nudist town, strip club, and night plane leaks |
| **Kotaku** | "GTA 6 leak 13: beach crowds, bike, Rockstar, CyberLeek" | `https://www.kotaku.com/gta-6-leak-13-beach-crowds-bike-rockstar-cyberleek-grand-theft-auto-2000727857` | Covers beach leak |
| **Kotaku** | "New GTA 6 leak shows game store selling physical discs" | `https://kotaku.com/new-gta-6-leak-shows-game-store-selling-physical-discs-as-leaker-claims-this-is-all-about-ownership-in-an-digital-only-era-2000727881` | Covers game store leak |
| **OpenCritic** | "GTA 6 leak 12 shows off even more strip club gameplay" | `https://opencritic.com/news/35697/gta-6-leak-12-shows-off-even-more-strip-club-gameplay` | Covers Nine1Nine nightclub leak |
| **CoinDesk** | "GTA 6 leaker cashes out of his own memecoin hours before Rockstar's gameplay reveal" | `https://www.coindesk.com/business/2026/08/27/gta-6-leaker-cashes-out-of-his-own-memecoin-hours-before-rockstar-s-gameplay-reveal` | Reports ~$271,000 cashed out via wrapped SOL |
| **Tom's Hardware** | "Take-Two subpoenas Microsoft for Windows device IDs of everyone in three Discord servers in GTA 6 leak hunt" | `https://www.tomshardware.com/video-games/console-gaming/take-two-subpoenas-microsoft-for-windows-device-ids-of-everyone-in-three-discord-servers-in-gta-6-leak-hunt` | Take-Two's legal response to leaks |
| **TorrentFreak** | "Take-Two expands GTA 6 leak hunt with DMCA subpoenas" | `https://torrentfreak.com/take-two-expands-gta-6-leak-hunt-with-dmca-subpoenas/` | Take-Two files DMCA applications against X accounts and YouTube channels |
| **RockstarIntel** | "Breaking: 7th GTA 6 gameplay video has leaked" | `https://rockstarintel.com/breaking-7th-gta-6-gameplay-video-has-leaked-shows-strip-club-refuelling-and-more/` | Hypercar 2 leak coverage |
| **RockstarIntel** | "Breaking 8th leaked gameplay video shows strip club and cutscene" | `https://rockstarintel.com/breaking-8th-gta-6-gameplay-leak-shows-strip-club-and-cutscene/` | Strip club leak coverage |
| **RockstarIntel** | "News 9th leaked gameplay video shows us the WASTED screen" | `https://rockstarintel.com/news-9th-leaked-gameplay-video-shows-us-the-wasted-screen/` | Gas/WASTED leak coverage |
| **GTA Base** | "GTA 6 leak reveals two gameplay clips and full Leonida map" | `https://www.gtabase.com/articles/gta-6/gta-6-leak-reveals-two-gameplay-clips-and-full-leonida-map` | Basketball and Random 1 leaks + map images |
| **Eurogamer** | "GTA 6 frontal nudity, dirt biking, dev menu leak" | `https://www.eurogamer.net/gta-6-frontal-nudity-dirt-biking-dev-menu-leak` | October leak coverage |

### 2.1 Take-Two Interactive Legal Response

Take-Two has already initiated legal action against the CyberLeek leak:

| Action | Date | Details |
|--------|------|---------|
| **DMCA Subpoena to Microsoft** | Aug 20, 2026 | Seeking IP addresses and phone numbers of everyone in three Discord servers |
| **DMCA Subpoena to Discord** | Aug 25, 2026 | Discord confirms order not yet served; assessing validity and scope |
| **DMCA Applications to X (Twitter)** | Aug 26, 2026 | Named X accounts and YouTube channels for takedown |
| **DMCA Applications to YouTube** | Aug 26, 2026 | Some named accounts may be impostors per TorrentFreak |
| **Platform-Wide Takedown Campaign** | Aug 20–26, 2026 | Take-Two actively pursuing all distribution points |

---

## 3. Download / Distribution Tracking Summary

### 3.1 Pirate Build Distribution Chain

**Build Version:** GTA 6 v1.0.2.1 (November 2026 Xbox Build)  
**Build Size:** 209 GB  
**Build Type:** Xbox console build (not PC native)  
**Release Method:** Torrent (magnet link) + Paid mirror download ($40)  
**Executable Status:** Released Nov 23, 2026 (after timer expiry)  
**PC Compatibility:** Requires Xbox emulation (e.g., RPCS3-style for Xbox, or recompilation projects)

### 3.2 Hosting Providers for Distribution Infrastructure

| Hosting Service | Domain(s) | Purpose | Takedown Target |
|----------------|-----------|---------|-----------------|
| **bedrive.ru** | `bedrive.ru` | ZIP file mirrors (The End of the Road, Lucia closeup, Stunt, An Extended Leek, hypercars, strip club, game store) | Russian file hosting — contact via registrar |
| **temp.sh** | `temp.sh` | Temporary file hosting (ZIP downloads, video files) | Temporary file service |
| **upload.ee** | `www.upload.ee` | Video file hosting (nudist town, plane night, plane video, basketball, random video) | Lithuanian file hosting |
| **gofile.io** | `gofile.io` | Video file hosting (taser video) | French file sharing service |
| **transfiles.ru** | `transfiles.ru` | Video file hosting (junkies video, random video) | Russian file hosting |
| **lufi.ethibox.fr** | `lufi.ethibox.fr` | Encrypted file sharing (prologue 1) | French encrypted file sharing |
| **upload.disroot.org** | `upload.disroot.org` | Encrypted file sharing (rideout customs) | Disroot (Belgian non-profit) |
| **arweave.net** | `arweave.net` | Permanent decentralized storage (full map, basketball video, map sneak peeks, random video) | Arweave Foundation — DMCA process available |
| **ar.io** | `ar.io` | Arweave gateway (map sneak peek 1) | Arweave Foundation |
| **vilenarios.com** | Multiple mirrors | Arweave gateway | Third-party Arweave gateway |
| **turbo-gateway.com** | Multiple mirrors | Arweave gateway | Third-party Arweave gateway |
| **raydium.io** | `raydium.io` | Solana token swap (for $LEEK donations) | DEX — report token for fraud |
| **dexscreener.com** | `dexscreener.com` | Token price tracking | Report token for fraud |
| **birdeye.so** | `birdeye.so` | Token analytics | Report token for fraud |

### 3.3 Torrent Magnet Link

| Build | Magnet Link | Tracker |
|-------|------------|---------|
| **GTA 6: Xbox Build 1.0.2.1 (NOV 2026)** | `magnet:?xt=urn:btih:465d6a0eac381e68ca77115f44f19f0c968b9590&tr=udp://open.tracker.cl:1337/announce` | `open.tracker.cl:1337` |
| **Torrent Hash (SHA-1)** | `465d6a0eac381e68ca77115f44f19f0c968b9590` | — |

---

## 4. Takedown Priority Matrix

### Tier 1 — Immediate Takedown (Active Distribution)

| Target | Type | URL(s) | Priority | Reason |
|--------|------|--------|----------|--------|
| `cyberleek.org` | Primary distribution | `https://cyberleek.org` | **CRITICAL** | Torrent magnet, paid downloads, SOL wallet, announcements |
| `cyberleek.cloud` | Incident desk | `https://cyberleek.cloud` | **CRITICAL** | Build links, discussion boards, Anon Wire |
| `cyberleek.co.uk` | Leak archive | `https://cyberleek.co.uk` | **CRITICAL** | 14-video leak chronology, edict targeting publishers |
| `bedrive.ru/db95` | ZIP mirror | `https://bedrive.ru/db95` | **HIGH** | "The End of the Road" content |
| `bedrive.ru/bb94` | ZIP mirror | `https://bedrive.ru/bb94` | **HIGH** | Lucia closeup 4K |
| `bedrive.ru/8c56` | ZIP mirror | `https://bedrive.ru/8c56` | **HIGH** | Stunt poll content |
| `temp.sh/BRAHT/end.zip` | ZIP download | `https://temp.sh/BRAHT/end.zip` | **HIGH** | "The End of the Road" |
| `temp.sh/HuTRt/jump.zip` | ZIP download | `https://temp.sh/HuTRt/jump.zip` | **HIGH** | Lucia closeup 4K |
| `temp.sh/HbzEm/video.zip` | ZIP download | `https://temp.sh/HbzEm/video.zip` | **HIGH** | "An Extended Leek" 24-min video |
| Upload.ee videos (8 files) | Video files | `upload.ee/files/19685052`, `19681203`, `19668811`, `19662951`, `19658673` etc. | **HIGH** | Direct gameplay video downloads |
| temp.sh videos (5 files) | Video files | `temp.sh/KRkCo`, `temp.sh/julnh`, `temp.sh/QVwth` etc. | **HIGH** | Direct gameplay video downloads |
| Arweave content (6+ files) | Permanent storage | `arweave.net/hhOoYZtHBqQi`, `arweave.net/GVTWJUbg27XLs`, `arweave.net/3XQv_9` etc. | **HIGH** | Decentralized permanent copies |
| `$LEEK` token | Crypto asset | CA: `ApZuxdpzMrbEYTGEzeY9afh5pj9d6qPRJCTgQYiipbKg` | **HIGH** | Funded $17M+ in donations; used for piracy funding |

### Tier 2 — Monitor & Escalate

| Target | Type | Reason |
|--------|------|--------|
| `cyberleek.us` | Leak tracker | News/leak reporting (lower priority) |
| `cyber-leek.website` | Intel board | Community voting (lower priority) |
| `cyberleek.asia` | Fan site | Video player + character database (appears to be fan site, not distribution) |
| `cyberleek.life` | Classified archive | Archive access |
| `thepiratebay.org` | Torrent index | GTA VI torrents may appear |
| `1337x.to` | Torrent site | Cloudflare-protected |
| `torrentgalaxy.to` | Torrent site | GTA VI torrents |
| `gofile.io` | File sharing | Taser video mirror |
| `transfiles.ru` | File hosting | Junkies + random video mirrors |
| `lufi.ethibox.fr` | Encrypted sharing | Prologue 1 mirror |
| `upload.disroot.org` | Encrypted sharing | Rideout customs mirror |
| Fake download domains (355+) | Malware sites | Reported by Cyberleek.cloud as "355+ domains pushing fake GTA 6 PC launchers" |

---

*End of Evidence.MD — Compiled from publicly available information on 2026-11-26*
*No personal identifiable information collected — only domain names, URLs, hosting infrastructure, and publicly reported financial data*

---

## 2. Known Torrent / Piracy Platforms

### 2.1 Major Torrent Sites (GTA VI Search Results)

The following platforms support torrent search for GTA VI content:

| Platform | Domain | Notes |
|----------|--------|-------|
| The Pirate Bay | `thepiratebay.org` | Major torrent index; search for GTA VI yields results |
| 1337x | `1337x.to` | Major torrent site; Cloudflare-protected; search for GTA VI |
| TorrentGalaxy | `torrentgalaxy.to` | Major torrent site; search for GTA VI |
| RARBG | N/A (defunct) | Formerly major repack/torrent group; mirrors may exist |

**Note:** Most major torrent sites are behind Cloudflare or Tor. Direct access from this browser was blocked by Cloudflare verification pages.

### 2.2 Repack / Crack Sites

| Platform | Domain | Notes |
|----------|--------|-------|
| FitGirl Repacks | `fitgirl-repacks.site` | WordPress site; searched for GTA VI — no results found (may not yet have a repack) |
| DODI Repacks | `dodi-repacks.site` | WordPress site; searched for GTA VI — no results found |
| SteamRIP | `steamrip.com` | WordPress site; searched for GTA VI — no results found |
| CrackWatch | `crackwatch.com` | Crack status tracker; GTA VI not yet listed on site |
| IsItCracked | `isitcracked.com` | Crack status tracker; redirects to CrackWatch |

**Note:** The absence of results on FitGirl, DODI, and SteamRIP suggests either (a) no authorized repack group has released GTA VI yet, or (b) these sites are using aggressive filtering/blocking.

---

## 3. Fake "Download" Sites (Malware Distribution)

Multiple fake GTA VI download sites exist that distribute malware rather than the actual game. These are documented by cybersecurity firms:

| Source | Article Title | Key Domains Mentioned |
|--------|--------------|----------------------|
| Cynet | "Download GTA6 for Free"? Inside the Malware Trap | Various fake download domains |
| ScamAdviser | Scam Alert: There Is No GTA 6 for PC (That Download Is Malware) | Scam download aggregators |
| McAfee | GTA 6 Is Out. So Are the Scams: What McAfee Experts Found | Fake game download sites |
| NordVPN | GTA VI malware and scams explained | Pirate download aggregators |
| Sangfor | GTA VI Cyber Scams: Fake Cracked Free Downloads Put Players at Risk | Scam download portals |
| TechRadar | Fake GTA 6 PC downloads are spreading malware through dark web | Dark web distribution |
| Neowin | Free GTA VI download? Be careful, it might be a scam | Various scam domains |
| ZDNET | (Article referenced in search results) | Various |
| Malwarebytes | (Article referenced in search results) | Various |
| Notebookcheck | (Article referenced in search results) | Various |

**These sites should also be reported** as they impersonate legitimate game downloads and distribute malware under the guise of GTA VI.

---

## 4. Social Media & Community Distribution

### 4.1 Reddit

- **r/Piracy** — Search results indicate GTA VI Fitgirl repack discussions; specific post URLs require authenticated access
- Reddit heavily filters piracy content; search results are often suppressed

### 4.2 X / Twitter

- Multiple accounts discuss GTA VI leaks and Cyberleek activities
- Search results are fragmented across `x.com` and `twitter.com`
- CYBERLEEK maintains presence across multiple social channels

### 4.3 Telegram

- Telegram channels referenced as distribution vector
- Specific channel URLs not identified from public search

---

## 5. Takedown Recommendation Priority

### Tier 1 — Immediate Action Required

| Domain | Reason | Takedown Target |
|--------|--------|-----------------|
| `cyberleek.cloud` | Active build distribution, 209 GB GTA VI torrent, active download links | Domain registrar + hosting provider |
| `cyberleek.org` | Token trading, build release announcements, active distribution | Domain registrar + hosting provider |
| `cyberleek.co.uk` | Primary identity, edict targeting publishers, leak chronology | Domain registrar + hosting provider |
| `cyberleek.us` | Active leak tracker, build distribution | Domain registrar + hosting provider |
| `cyber-leek.website` | Intel board, community distribution hub | Domain registrar + hosting provider |
| `cyberleek.asia` | Video distribution, character files, contact desk | Domain registrar + hosting provider |
| `cyberleek.life` | Classified archive, network access | Domain registrar + hosting provider |

### Tier 2 — Monitor & Escalate

| Domain | Reason | Takedown Target |
|--------|--------|-----------------|
| `thepiratebay.org` | Torrent index; GTA VI torrents may appear | DMCA agent (The Pirate Bay) |
| `1337x.to` | Torrent site; Cloudflare-protected | DMCA agent (1337x) |
| `torrentgalaxy.to` | Torrent site | DMCA agent |
| All fake download domains identified by cybersecurity firms | Malware distribution + copyright infringement | Individual domain registrars |

---

## 6. Evidence Links (Source URLs for This Report)

| Data Point | Source URL |
|-----------|------------|
| CYBERLEEK Incident Desk (GTA 6 on PC) | `https://cyberleek.cloud` |
| CYBERLEEK Token / Solana details | `https://cyberleek.org` |
| CYBERLEEK Edict / Identity | `https://cyberleek.co.uk` |
| CYBERLEEK Leak Tracker | `https://cyberleek.us` |
| CYBERLEEK Leak Matrix / Voting | `https://cyber-leek.website` |
| CYBERLEEK Asia / Intel Terminal | `https://cyberleek.asia` |
| CYBERLEEK Classified Archive | `https://cyberleek.life` |
| Bing Search — GTA VI piracy | `https://www.bing.com/search?q=GTA+VI+free+download+torrent+cracked` |
| Bing Search — Cyberleek domains | `https://www.bing.com/search?q=Cyberleek+Grand+Theft+Auto+VI+leak+piracy` |
| Cynet malware article | `https://www.cynet.com` |
| ScamAdviser article | `https://www.scamadviser.com` |
| McAfee article | `https://www.mcafee.com` |
| NordVPN article | `https://www.nordvpn.com` |

---

## 7. Technical Notes

### 7.1 Access Limitations

- **Cloudflare Protection:** Major torrent sites (1337x, PirateBay, TorrentGalaxy) are behind Cloudflare bot verification, preventing direct crawling
- **Bing Search Filtering:** Microsoft Bing heavily filters piracy-related results; `site:` operators return noisy results for terms containing "Grand" (matches dictionary definitions)
- **Reddit Blocking:** Reddit returns 500 errors for authenticated search; unauthenticated search suppresses piracy content
- **Web Search API:** External search APIs returned HTTP 402 (payment-gated) errors
- **CrackWatch:** Direct access failed with ERR_TUNNEL_CONNECTION_FAILED; GTA VI not yet listed

### 7.2 Recommended Next Steps

1. **WHOIS lookups** for all 7+ CYBERLEEK domains to identify registrars and registrant info
2. **DNS/hosting provider identification** for each domain (who hosts cyberleek.cloud, cyberleek.org, etc.)
3. **Archive.org** snapshots of all CYBERLEEK domains for evidence preservation before takedowns
4. **Monitor CrackWatch** (`crackwatch.com`) for future crack status updates
5. **Monitor Reddit r/Piracy** via API for new GTA VI piracy posts
6. **Identify specific torrent magnet links** from the CYBERLEEK announcements
7. **Contact Solana DEX platforms** (Raydium, Birdeye) about the $LEEK token for potential freezing/reporting

### 7.3 Solana Token Freezing

The Cyberleek token ($LEEK) on Solana **may be freeze-able** through:
- **Solana Token Freeze Authority:** If the mint authority retains freeze capability
- **Raydium/DEX Reporting:** Report the token as related to illegal activity
- **Token CA:** `ApZuxdpzMrbEYTGEzeY9afh5pj9d6qPRJCTgQYiipbKg`

---

*End of Evidence.MD — Compiled from publicly available information on 2026-11-26*
*No personal identifiable information collected — only domain names and hosting infrastructure*
