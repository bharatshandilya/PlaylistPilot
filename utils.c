#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "song.h"

#define MAX_SONGS 1000

void printHeader() {
    printf("♫  _____ __    _____ __ __ __    _____ _____ _____   _____ _____ __    _____ _____  ♫\n♫ |  _  |  |  |  _  |  |  |  |  |     |   __|_   _| |  _  |     |  |  |     |_   _| ♫\n♫ |   __|  |__|     |_   _|  |__|-   -|__   | | |   |   __|-   -|  |__|  |  | | |   ♫\n♫ |__|  |_____|__|__| |_| |_____|_____|_____| |_|   |__|  |_____|_____|_____| |_|   ♫\n♫                                                                                   ♫\n");
}

int loadSongsFromCSV(const char *song_database, Song songs[])
//songs is array of song structure which will be used to store songs.
{
    FILE *file = fopen(song_database, "r"); // opened in read mode
    //this returns a FILE pointer stored in file variable 
    if (!file) {
        perror("Error opening CSV file");
        return 0;
    }

    char line[256]; //array of 256 elements to store each line 
    int count = 0; // no. of songs loaded

    fgets(line, sizeof(line), file);//read a line from file and store it in line array

    while (fgets(line, sizeof(line), file) && count < MAX_SONGS) 
    //loop runs until no more lines are left in the file or count reaches maximum(1000)
    {
        char *token = strtok(line, ","); //split the lines at commas
        if (token) strcpy(songs[count].title, token); // used to copy title (if not null)

        token = strtok(NULL, ","); // null is used to continue from the previous string
        if (token) strcpy(songs[count].artist, token); //artist

        token = strtok(NULL, ",");
        if (token) strcpy(songs[count].genre, token); //genre

        count++;
    }

    fclose(file);
    return count;
}

void createPlaylist(const char *playlistName) {
    char filename[128];
    sprintf(filename, "playlist_%s.csv", playlistName); //only playlist name is entered. playlist_ and .csv is automatically attached.
    FILE *file = fopen(filename, "w"); // writemode
    if (!file) {
        printf("Failed to create playlist %s\n", playlistName);
        return;
    }

    fprintf(file, "Title,Artist,Genre\n");
    fclose(file);
}

void addSongToPlaylist(Song song, const char *playlistName) // song is structure
{
    char filename[128];
    sprintf(filename, "playlist_%s.csv", playlistName);
    //sprintf stores string in filename
    FILE *file = fopen(filename, "a"); //append mode. file created if not exist
    if (!file) {
        printf("Failed to open playlist %s\n", playlistName);
        return;
    }
    // Check if the song fields are not empty before writing
    if (strlen(song.title) > 0 && strlen(song.artist) > 0 && strlen(song.genre) > 0) {
        fprintf(file, "%s,%s,%s\n", song.title, song.artist, song.genre);
    }

fclose(file);
}

void viewPlaylist(const char *playlistName) {
    char filename[128];
    sprintf(filename, "playlist_%s.csv", playlistName);
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No playlist found with name \"%s\"\n", playlistName);
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) 
    //fgets read each line and store in line array. while loop runs till no more lines to read are left
    {
        printf("%s", line);
    }

    fclose(file);
}

void filterSongsByGenre(Song songs[], int count, const char *genre) {
    int found = 0; //song not found 
    for (int i = 0; i < count; i++) 
    //iterate through each song in song array
    {
        if (strcasestr(songs[i].genre, genre)) { //case insensitive string searchingt
            if (!found) {
                printf("Title by Artist [Genre]\n");
                found = 1;
            }
            printf("%s by %s [%s]\n", songs[i].title, songs[i].artist, songs[i].genre);
        }
    }
    if (!found) {
        printf("No songs found in genre \"%s\"\n", genre);
    }
}

void filterSongsByTitle(Song songs[], int count, const char *title) 
//same as previous
{
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcasestr(songs[i].title, title)) {
            if (!found) {
                printf("Title by Artist [Genre]\n");
                found = 1;
            }
            printf("%s by %s [%s]\n", songs[i].title, songs[i].artist, songs[i].genre);
        }
    }
    if (!found) {
        printf("No songs found with title \"%s\"\n", title);
    }
}

void filterSongsByArtist(Song songs[], int count, const char *artist) {
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcasestr(songs[i].artist, artist)) {
            if (!found) {
                printf("Title by Artist [Genre]\n");
                found = 1;
            }
            printf("%s by %s [%s]\n", songs[i].title, songs[i].artist, songs[i].genre);
        }
    }
    if (!found) {
        printf("No songs found by \"%s\"\n", artist);
    }
}

void filterSongsByGenreInPlaylist(const char *playlistName, const char *genre) {
    char filename[128];
    sprintf(filename, "playlist_%s.csv", playlistName);
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No playlist found with name \"%s\"\n", playlistName);
        return;
    }

    char line[256];
    fgets(line, sizeof(line), file); 
    int found = 0;
    char title[50], artistName[50], genreName[50]; //variables to track if any songs were found

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, ",");
        strcpy(title, token);

        token = strtok(NULL, ",");
        strcpy(artistName, token);

        token = strtok(NULL, ",");
        strcpy(genreName, token);

        if (strcasestr(genreName, genre)) {
            if (!found) {
                printf("Title,Artist,Genre\n");
                found = 1;
            }

            printf("%s,%s,%s\n", title, artistName, genreName);
        }
    }

    if (!found) {
        printf("No songs found in genre \"%s\" in playlist \"%s\"\n", genre, playlistName);
    }

    fclose(file);
}

void filterSongsByTitleInPlaylist(const char *playlistName, const char *title) {
    char filename[128];
    sprintf(filename, "playlist_%s.csv", playlistName);
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No playlist found with name \"%s\"\n", playlistName);
        return;
    }

    char line[256];
    fgets(line, sizeof(line), file); 
    int found = 0;
    char titleName[50], artistName[50], genre[50];

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, ",");
        strcpy(titleName, token);

        if (strcasestr(titleName, title)) {
            if (!found) {
                printf("Title,Artist,Genre\n");
                found = 1;
            }
            token = strtok(NULL, ",");
            strcpy(artistName, token);

            token = strtok(NULL, ",");
            strcpy(genre, token);

            printf("%s,%s,%s\n", titleName, artistName, genre);
        } else {
            strtok(NULL, "\n");
        }
    }

    if (!found) {
        printf("No songs found with title \"%s\" in playlist \"%s\"\n", title, playlistName);
    }

    fclose(file);
}

void filterSongsByArtistInPlaylist(const char *playlistName, const char *artist) {
    char filename[128];
    sprintf(filename, "playlist_%s.csv", playlistName);
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No playlist found with name \"%s\"\n", playlistName);
        return;
    }

    char line[256];
    fgets(line, sizeof(line), file); 
    int found = 0;
    char title[50], artistName[50], genre[50];

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, ",");
        strcpy(title, token);

        token = strtok(NULL, ",");
        strcpy(artistName, token);

        if (strcasestr(artistName, artist)) {
            if (!found) {
                printf("Title,Artist,Genre\n");
                found = 1;
            }
            token = strtok(NULL, ",");
            strcpy(genre, token);

            printf("%s,%s,%s\n", title, artistName, genre);
        }
    }

    if (!found) {
        printf("No songs found by \"%s\" in playlist \"%s\"\n", artist, playlistName);
    }

    fclose(file);
}

void showPlaylists() {
    DIR *dir; //dir = directory
    struct dirent *ent;
    if ((dir = opendir(".")) != NULL) {
        printf("Available Playlists:\n");
        while ((ent = readdir(dir)) != NULL){
            if (strstr(ent->d_name, "playlist_") != NULL && strstr(ent->d_name, ".csv") != NULL) 
            //if statement ensures that the file contains playlist_ and .csv
            {
                char playlistName[128];
                strcpy(playlistName, ent->d_name); //copy the filename into playlist array
                playlistName[strlen(playlistName) - 4] = '\0'; // remove .csv
                printf("%s\n", playlistName + 9); // remove playlist_
            }
        }
        closedir(dir);
    } else {
        printf("Error opening directory\n");
    }
}

void deletePlaylist(const char *playlistName) {
    char filename[128];
    sprintf(filename, "playlist_%s.csv", playlistName);
    if (remove(filename) == 0) 
    //remove used to delete file from the system (stdlib function)
    {
        printf("Playlist \"%s\" deleted successfully.\n", playlistName);
    } else {
        printf("Error deleting playlist \"%s\".\n", playlistName);
    }
}

int main() {
    printHeader();

    Song songs[MAX_SONGS]; //array of song structures. size(max songs)
    int songCount = loadSongsFromCSV("song_database.csv", songs); //load songs from file into song array

    int choice; //variable for index selection
    char playlistName[50], 
    keyword[50]; //search keyword
    int selectedIndex;
    char input[100]; //input string

    while (1) 
    //infinite loop. exits only when user chooses to exit
    {
        printf("\n1. Create Playlist\n2. Add Song to Playlist\n3. Search Songs\n4. Show Playlists\n5. View Playlist\n6. Delete Playlist\n7. Exit\n> "); //print main menu
        fgets(input, sizeof(input), stdin); //takes user input and store in input
        if (sscanf(input, "%d", &choice) != 1) 
        //convert input string into integer
        {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter playlist name: ");
                fgets(playlistName, sizeof(playlistName), stdin);
                playlistName[strcspn(playlistName, "\n")] = 0; //removes newline character and \n is replaced by \0
                createPlaylist(playlistName);
                break;

                case 2: {
                    printf("Add Song to Playlist\n");
                    printf("1. Manually Add Song\n");
                    printf("2. Search for a Song in Database\n");
                    fgets(input, sizeof(input), stdin);
                    int addChoice;
                    if (sscanf(input, "%d", &addChoice) != 1 || addChoice < 1 || addChoice > 2) {
                        printf("Invalid choice.\n");
                        continue;
                    }
                
                    if (addChoice == 1) {
                        printf("Enter playlist name: ");
                        fgets(playlistName, sizeof(playlistName), stdin);
                        playlistName[strcspn(playlistName, "\n")] = 0;
                
                        Song song;
                        printf("Enter song title: ");
                        fgets(song.title, sizeof(song.title), stdin);
                        song.title[strcspn(song.title, "\n")] = 0;
                
                        printf("Enter song artist: ");
                        fgets(song.artist, sizeof(song.artist), stdin);
                        song.artist[strcspn(song.artist, "\n")] = 0;
                
                        printf("Enter song genre: ");
                        fgets(song.genre, sizeof(song.genre), stdin);
                        song.genre[strcspn(song.genre, "\n")] = 0;
                
                        addSongToPlaylist(song, playlistName);
                        printf("Song added successfully to playlist \"%s\".\n", playlistName);
                    } 
                    else if (addChoice == 2) {
                        printf("Search by:\n");
                        printf("1. Title\n");
                        printf("2. Artist\n");
                        printf("3. Genre\n");
                        fgets(input, sizeof(input), stdin);
                        int searchBy;
                        if (sscanf(input, "%d", &searchBy) != 1 || searchBy < 1 || searchBy > 3) {
                            printf("Invalid choice.\n");
                            continue;
                        }
                
                        printf("Enter keyword to search: ");
                        fgets(keyword, sizeof(keyword), stdin);
                        keyword[strcspn(keyword, "\n")] = 0;
                
                        Song song;
                        int found = 0;
                
                        for (int i = 0; i < songCount; i++) {
                            if ((searchBy == 1 && strcasestr(songs[i].title, keyword)) ||
                                (searchBy == 2 && strcasestr(songs[i].artist, keyword)) ||
                                (searchBy == 3 && strcasestr(songs[i].genre, keyword))) {
                                song = songs[i];
                                found = 1;
                                break;
                            }
                        }
                
                        if (found) {
                            printf("Song found: \"%s\" by %s [%s]\n", song.title, song.artist, song.genre);
                            printf("Enter playlist name to add this song: ");
                            fgets(playlistName, sizeof(playlistName), stdin);
                            playlistName[strcspn(playlistName, "\n")] = 0;
                            addSongToPlaylist(song, playlistName);
                            printf("Song added to playlist \"%s\".\n", playlistName);
                        } 
                        else {
                            printf("Song not found in database. Do you want to add it manually? (y/n): ");
                            fgets(input, sizeof(input), stdin);
                            if (input[0] == 'y' || input[0] == 'Y') {
                                printf("Enter playlist name: ");
                                fgets(playlistName, sizeof(playlistName), stdin);
                                playlistName[strcspn(playlistName, "\n")] = 0;
                
                                printf("Enter song title: ");
                                fgets(song.title, sizeof(song.title), stdin);
                                song.title[strcspn(song.title, "\n")] = 0;
                
                                printf("Enter song artist: ");
                                fgets(song.artist, sizeof(song.artist), stdin);
                                song.artist[strcspn(song.artist, "\n")] = 0;
                
                                printf("Enter song genre: ");
                                fgets(song.genre, sizeof(song.genre), stdin);
                                song.genre[strcspn(song.genre, "\n")] = 0;
                
                                addSongToPlaylist(song, playlistName);
                                printf("Song added manually to playlist \"%s\".\n", playlistName);
                            }
                        }
                    }
                    break;
                }
                
            case 3:
                printf("Search in:\n");
                printf("1. Entire Song Database\n");
                printf("2. A Specific Playlist\n");
                fgets(input, sizeof(input), stdin);
                int searchChoice;
                if (sscanf(input, "%d", &searchChoice) != 1 || searchChoice < 1 || searchChoice > 2) {
                    printf("Invalid choice.\n");
                    continue;
                }

                printf("Search by:\n");
                printf("1. Artist\n");
                printf("2. Genre\n");
                printf("3. Title\n");
                fgets(input, sizeof(input), stdin);
                int filterChoice;
                if (sscanf(input, "%d", &filterChoice) != 1 || filterChoice < 1 || filterChoice > 3) {
                    printf("Invalid choice.\n");
                    continue;
                }

                printf("Enter keyword to filter: ");
                fgets(keyword, sizeof(keyword), stdin);
                keyword[strcspn(keyword, "\n")] = 0; 

                if (searchChoice == 1) {
                    if (filterChoice == 1) {
                        filterSongsByArtist(songs, songCount, keyword);
                    } else if (filterChoice == 2) {
                        filterSongsByGenre(songs, songCount, keyword);
                    } else if (filterChoice == 3) {
                        filterSongsByTitle(songs, songCount, keyword);
                    }
                } else if (searchChoice == 2) {
                    printf("Enter playlist name: ");
                    fgets(playlistName, sizeof(playlistName), stdin);
                    playlistName[strcspn(playlistName, "\n")] = 0; 
                    if (filterChoice == 1) {
                        filterSongsByArtistInPlaylist(playlistName, keyword);
                    } else if (filterChoice == 2) {
                        filterSongsByGenreInPlaylist(playlistName, keyword);
                    } else if (filterChoice == 3) {
                        filterSongsByTitleInPlaylist(playlistName, keyword);
                    }
                }
                break;
            case 4:
                showPlaylists();
                break;
            case 5:
                printf("Enter playlist name: ");
                fgets(playlistName, sizeof(playlistName), stdin);
                playlistName[strcspn(playlistName, "\n")] = 0; 
                viewPlaylist(playlistName);
                break;
            case 6:
                printf("Enter playlist name: ");
                fgets(playlistName, sizeof(playlistName), stdin);
                playlistName[strcspn(playlistName, "\n")] = 0; 
                deletePlaylist(playlistName);
                break;
            case 7:
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        if (choice != 7) {
            printf("Do you want to continue? (y/n): ");
            fgets(input, sizeof(input), stdin);
            if (input[0] == 'n' || input[0] == 'N') {
                break;
            }
        }
    }

    return 0;
}