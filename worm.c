// A simple variant of the game Snake
//
// Used for teaching in classes
//
// Franz Regensburger
// Ingolstadt University of Applied Sciences
// (C) 2011
//

#include <curses.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#include "prep.h"
#include "messages.h"
#include "worm.h"
#include "worm_model.h"
#include "board_model.h"

// ********************************************************************************************
// Constants, data structures
// ********************************************************************************************

#define true 1
#define false 0



// ********************************************************************************************
// Global variables
// ********************************************************************************************

// ********************************************************************************************
// Forward declarations of functions
// ********************************************************************************************
// This avoids problems with the sequence of function declarations inside the code.
// Note: this kind of problem is solved by header files later on!

// Management of the game
void initializeColors();
void readUserInput(struct worm* aworm, enum GameStates* agame_state );
enum ResCodes doLevel();

// ********************************************************************************************
// Functions
// ********************************************************************************************

// ************************************
// Management of the game
// ************************************

// Initialize colors of the game
 void initializeColors() {
 // Define colors of the game
 start_color();
 init_pair(COLP_USER_WORM,  COLOR_GREEN,   COLOR_BLACK);
 init_pair(COLP_FREE_CELL,  COLOR_BLACK,   COLOR_BLACK);
 init_pair(COLP_FOOD_1,     COLOR_YELLOW,  COLOR_BLACK); 
 init_pair(COLP_FOOD_2,     COLOR_MAGENTA, COLOR_BLACK);
 init_pair(COLP_FOOD_3,     COLOR_CYAN,    COLOR_BLACK);
 init_pair(COLP_BARRIER,    COLOR_RED,     COLOR_BLACK);
 }

void readUserInput(struct worm* aworm, enum GameStates* agame_state) {
    int ch;

    // Read input from user
    ch = getchar();

    // Process input
    switch (ch) {
        case 'w':
            // Move up
            aworm->dx = 0;
            aworm->dy = -1;
            break;

        case 's':
            // Move down
            aworm->dx = 0;
            aworm->dy = 1;
            break;

        case 'a':
            // Move left
            aworm->dx = -1;
            aworm->dy = 0;
            break;

        case 'd':
            // Move right
            aworm->dx = 1;
            aworm->dy = 0;
            break;

        case 'g':
            // For development: let the worm grow by BONUS_3 elements
            growWorm(aworm, BONUS_3);
            break;

        default:
            // Ignore other keys
            break;
    }
}
enum ResCodes doLevel() {
    struct worm userworm;       // Aktuell nutzen wir nur einen Wurm im Spiel
    struct board theboard;      // Spielfeldstruktur
    enum GameStates game_state; // Der aktuelle Spielzustand
    enum ResCodes res_code;     // Ergebniscode für die Initialisierungen
    struct pos bottomLeft;      // Position für die Initialisierung des Wurms
    bool end_level_loop = false;

    // Initialisierung des Spiels
    game_state = WORM_GAME_ONGOING;

    // Spielfeld initialisieren
    res_code = initializeBoard(&theboard);
    if (res_code != RES_OK) {
        return res_code;
    }

    // Level initialisieren
    res_code = initializeLevel(&theboard);
    if (res_code != RES_OK) {
        return res_code;
    }

    // Startposition des Wurms definieren
    bottomLeft.y = getLastRowOnBoard(&theboard);
    bottomLeft.x = 0;

    // Wurm initialisieren (mit neuer Parameter für Länge)
    res_code = initializeWorm(&userworm, WORM_LENGTH, WORM_INITIAL_LENGTH,
                              bottomLeft, WORM_RIGHT, COLP_USER_WORM);
    if (res_code != RES_OK) {
        return res_code;
    }

    // Zeige den Wurm in der initialen Position
    showWorm(&theboard, &userworm);

    // Hauptschleife des Spiels
    while (!end_level_loop) {
        // Aktualisiere den Spielstatus
        cleanWormTail(&userworm, &theboard);
        moveWorm(&theboard, &userworm, &game_state);
        showWorm(&theboard, &userworm);
        showStatus(&theboard, &userworm);

        // Zeige alle Updates an
        refresh();

        // Prüfe, ob das Level abgeschlossen ist
        if (getNumberOfFoodItems(&theboard) == 0) {
            end_level_loop = true;
        }
    }

    // Behandlung nach dem Verlassen der Hauptschleife
    switch (game_state) {
        case WORM_GAME_ONGOING:
            if (getNumberOfFoodItems(&theboard) == 0) {
                showDialog("Sie haben diese Runde erfolgreich beendet !!!",
                           "Bitte Taste drücken");
            } else {
                showDialog("Interner Fehler!", "Bitte Taste drücken");
                // Fehlercode setzen
                res_code = RES_INTERNAL_ERROR;
            }
            break;

        case WORM_GAME_QUIT:
            // Benutzer hat das Spiel mit 'q' abgebrochen
            showDialog("Sie haben die aktuelle Runde abgebrochen!",
                       "Bitte Taste drücken");
            break;

        case WORM_CRASH:
            showDialog("Sie haben das Spiel verloren,"
                       " weil Sie in die Barriere gefahren sind",
                       "Bitte Taste drücken");
            break;

        case WORM_OUT_OF_BOUNDS:
            showDialog("Sie haben das Spiel verloren,"
                       " weil Sie das Spielfeld verlassen haben!",
                       "Bitte Taste drücken");
            break;

        case WORM_CROSSING:
            showDialog("Sie haben das Spiel verloren,"
                       " weil Sie mit sich selbst kollidiert sind!",
                       "Bitte Taste drücken");
            break;

        default:
            showDialog("Unbekannter Fehler!", "Bitte Taste drücken");
            res_code = RES_INTERNAL_ERROR;
            break;
    }

    return res_code;
}

// ********************************************************************************************
// MAIN
// ********************************************************************************************
// Preset res_code for rest of the function

int main(void) {    
    enum ResCodes res_code;         // Result code from functions

    // Here we start
    initializeCursesApplication();  // Init various settings of our application
    initializeColors();             // Init colors used in the game

    // Maximal LINES and COLS are set by curses for the current window size.
    // Note: we do not cope with resizing in this simple examples!

    // Check if the window is large enough to display messages in the message area
    // a has space for at least one line for the worm
    if ( LINES < ROWS_RESERVED + MIN_NUMBER_OF_ROWS || COLS < MIN_NUMBER_OF_COLS ) {
        // Since we not even have the space for displaying messages
        // we print a conventional error message via printf after
        // the call of cleanupCursesApp()
        cleanupCursesApp();
        printf("Das Fenster ist zu klein: wir brauchen mindestens %dx%d\n",
                MIN_NUMBER_OF_COLS, MIN_NUMBER_OF_ROWS + ROWS_RESERVED );
      res_code = RES_FAILED;
    } else {
        res_code = doLevel();
        cleanupCursesApp();
    }

    return res_code;
}

