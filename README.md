# PlaylistPilot

PlaylistPilot is a simple C program that manages a song database and allows you to create playlists using CSV files.

## Features
- Load songs from `song_database.csv`
- Create playlists and save them as CSV files
- Add songs by searching the database
- Filter and view songs by title, artist, or genre
- Delete playlists when no longer needed

## Files
- `utils.c` — main program & helper functions
- `song.h` — struct definition
- `song_database.csv` — sample database of songs


# Usage
When you run the program, a menu appears with options to:
Create a new playlist
Add songs to a playlist
Search/filter songs by title, artist, or genre
View playlists
Delete playlists
Exit
Playlists are stored as CSV files (e.g., playlist_Rock.csv).

# Example CSV Format
song_database.csv should look like this:
Title,Artist,Genre
Shape of You,Ed Sheeran,Pop
Blinding Lights,The Weeknd,Synthpop
Thunderstruck,AC/DC,Rock

# License
This project is licensed under the MIT License — see the LICENSE file for details.
