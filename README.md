# Spotify Stats

A command-line application written in C for analysing personal Spotify
streaming history, with customisable statistics, rankings, filters and
persistent exclusion management.

The project was developed independently following the completion of
COMP1511 (Programming Fundamentals) at UNSW, as a practical way to
extend my programming knowledge and explore data structures,
algorithms and software development in C.

## Motivation

This project originated from inconsistencies I encountered in
third-party Spotify statistics platforms, including duplicated tracks,
incorrect stream counts and limited filtering options.

Spotify Stats processes Spotify's Extended Streaming History directly,
giving users greater control over how their listening statistics are
calculated and displayed, without relying on external APIs or services.

## Features

### Listening statistics

- Total streams and listening time
- Average stream duration
- Unique tracks, artists and albums
- Longest individual stream
- Track, artist and album rankings
- Ranking by stream count or total listening time

### Customisable filtering

- Artist, album and track name
- Spotify track URI
- Year and custom date ranges
- Minimum playback duration
- Multiple simultaneous filters

### Exclusion management

- Exclude individual tracks or entire artists from statistics
- Restore previously excluded items
- Persistent exclusions stored in a separate JSON file
- Interactive selection when multiple tracks match a name
- View currently excluded tracks and artists

Exclusions are non-destructive: the original streaming history
remains unchanged.

## Getting Started

### Requirements

- GCC (C17)
- GNU Make
- Linux or Windows Subsystem for Linux (WSL)

The project uses the cJSON library for JSON parsing and serialisation,
included in the repository.

### Compilation

From the root directory of the repository:

```bash
make
```

### Importing Spotify Data

1. Request your Extended Streaming History through your Spotify
   account's privacy settings.
2. Extract the downloaded archive.
3. Place the audio streaming history JSON files in `data/raw/`.

The application automatically imports the JSON files in this directory.

Personal streaming history is not included in the repository.

## Usage

Run the application without arguments to display the command reference:

```bash
./spotify
```

### Commands

| Command | Description |
|---------|-------------|
| `summary [options]` | Display listening statistics |
| `top <tracks\|artists\|albums> [options]` | Generate rankings |
| `exclude <track\|artist> <target>` | Exclude an item |
| `restore <track\|artist> <target>` | Restore an excluded item |
| `exclusions` | Display current exclusions |
| `help` | Display the command reference |

### Filter Options

| Option | Description |
|--------|-------------|
| `--artist <name>` | Filter by artist |
| `--album <name>` | Filter by album |
| `--track <name>` | Filter by track name |
| `--uri <uri>` | Filter by Spotify track URI |
| `--year <YYYY>` | Filter by year |
| `--from <YYYY-MM-DD>` | Set an inclusive start date |
| `--to <YYYY-MM-DD>` | Set an inclusive end date |
| `--min-duration <sec>` | Set minimum playback duration |

### Ranking Options

These options are available for the `top` command.

| Option | Description | Default |
|--------|-------------|---------|
| `--by <streams\|time>` | Ranking metric | `streams` |
| `--limit <n>` | Maximum number of results | `10` |

### Examples

Display overall listening statistics:

```bash
./spotify summary
```

Display statistics for an artist during a particular year:

```bash
./spotify summary --artist NewJeans --year 2025
```

Rank the 20 most listened-to artists by listening time:

```bash
./spotify top artists --by time --limit 20
```

Rank tracks by a particular artist, excluding streams shorter
than 30 seconds:

```bash
./spotify top tracks --artist BLACKPINK --min-duration 30
```

Rank albums within a custom date range:

```bash
./spotify top albums --from 2024-01-01 --to 2024-12-31
```

Exclude a track from statistics:

```bash
./spotify exclude track "Better Days"
```

Restore a previously excluded track:

```bash
./spotify restore track "Better Days"
```

View all current exclusions:

```bash
./spotify exclusions
```

## Project Structure

```text
spotify-stats/
├── src/
│   ├── main.c
│   ├── streams.c / streams.h
│   ├── stats.c / stats.h
│   ├── hash_table.c / hash_table.h
│   ├── filter.c / filter.h
│   ├── exclusions.c / exclusions.h
│   ├── cli.c / cli.h
│   ├── output.c / output.h
│   └── utils.c / utils.h
├── lib/
│   ├── cJSON.c
│   └── cJSON.h
├── data/
│   ├── raw/
│   └── exclusions.json
├── Makefile
├── .gitignore
└── README.md
```

### Module Responsibilities

| Module | Responsibility |
|--------|----------------|
| `main` | Application entry point and command dispatch |
| `streams` | Importing, parsing and storing streaming history |
| `stats` | Statistical calculations, aggregation and rankings |
| `hash_table` | Generic hash table implementation |
| `filter` | Filtering streaming history |
| `exclusions` | Persistent track and artist exclusions |
| `cli` | Command-line parsing, validation and execution |
| `output` | Terminal formatting and presentation |
| `utils` | Shared utility functions and file I/O |

## Technical Implementation

The application implements several data structures and programming
techniques beyond those covered in introductory programming courses:

- Dynamically resizing arrays using `realloc`
- Generic hash tables with separate chaining
- Dynamic hash table resizing and load factor management
- Generic value storage using `void` pointers
- Function pointers for reusable aggregation and sorting logic
- Hash-based statistical aggregation
- Sorting using `qsort`
- In-place array compaction
- Explicit memory ownership and shallow/deep copying
- JSON parsing and serialisation
- Persistent file storage
- Command-line argument parsing and interactive input
- Modular software architecture

Hash tables provide expected constant-time lookup and insertion
(amortised for resizing), allowing statistical aggregation to scale
efficiently with large streaming histories.

## Testing

The application has been tested using a real Spotify streaming history
containing approximately 198,000 stream records.

Testing includes:

- Individual function testing
- Manual verification of statistical calculations
- Hash table resizing and collision handling
- Combined filtering operations
- Command-line argument validation
- Exclusion and restoration persistence
- Interactive input and cancellation
- Memory leak and memory access checks using Valgrind

## Development Roadmap

- [x] Streaming history import and storage
- [x] Basic statistics and hash table implementation
- [x] Statistical aggregation and rankings
- [x] Customisable filtering
- [x] Persistent exclusion management
- [x] Interactive command-line interface
- [ ] Unicode-aware formatting, error handling and refactoring
- [ ] Advanced statistics and listening analytics
- [ ] Graphical user interface

## Known Limitations

- Terminal column alignment may be inconsistent for some Unicode
  characters.
- Error reporting requires further standardisation.
- Tracks with different Spotify URIs are treated as distinct tracks.
- Statistics are based on locally imported Spotify data and do not
  update automatically.

## Author

Felix Rohloff

Advanced Mathematics and Electrical Engineering student at UNSW Sydney.

---

This is an independent personal project and is not affiliated with
Spotify or stats.fm.