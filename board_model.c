// A simple variant of the game Snake
//
// Used for teaching in classes
//
// Author:
// Franz Regensburger
// Ingolstadt University of Applied Sciences
// (C) 2011
//
// The board model

#include <curses.h>
#include "worm.h"
#include "board_model.h"

// *************************************************
// Placing and removing items from the game board
// Check boundaries of game board
// *************************************************

// Place an item onto the curses display.
void placeItem(struct board* aboard ,int y, int x, enum BoardCodes board_code , chtype symbol, enum ColorPairs color_pair) {

    //  Store item on the display (symbol code)
    move(y, x);                         // Move cursor to (y,x)
    attron(COLOR_PAIR(color_pair));     // Start writing in selected color
    addch(symbol);                      // Store symbol on the virtual display
    attroff(COLOR_PAIR(color_pair));    // Stop writing in selected color
    aboard->cells[y][x] = board_code;   // Mark the cell with the given board code

}


// Getters

// Get the last usable row on the display
 int getLastRowOnBoard(struct board* aboard) {
 return aboard->last_row;
 }
// Get the last usable column on the display
int getNumberOfFoodItems(struct board* aboard);
enum BoardCodes getContentAt(struct board* aboard, struct pos position);
void setNumberOfFoodItems(struct board* aboard, int n);
void setNumberOfFoodItems(struct board* aboard, int n);


enum ResCodes initializeLevel(struct board* aboard) {
    int i; // Lokale Schleifenvariablen
    int x, y; // Variablen für Schleifen
    int barrier_length;

    // @002: Spielfeld und Bildschirmpuffer mit leeren Zellen füllen
    for (y = 0; y <= aboard->last_row; y++) {
        for (x = 0; x <= aboard->last_col; x++) {
            placeItem(aboard, y, x, SYMBOL_FREE_CELL, COLP_FREE_CELL, BC_FREE_CELL);
        }
    }

    // @003: Horizontale Linie für die Nachrichtenzone (außerhalb des Spielfelds)
    y = aboard->last_row + 1; // Erste Zeile der Nachrichtenzone
    for (x = 0; x <= aboard->last_col; x++) {
        move(y, x);
        attron(COLOR_PAIR(COLP_BARRIER));
        addch(SYMBOL_BARRIER);
        attroff(COLOR_PAIR(COLP_BARRIER));
    }

    // Rechte Spielfeldgrenze markieren
    for (y = 0; y <= aboard->last_row; y++) {
        placeItem(aboard, y, aboard->last_col, SYMBOL_BARRIER, COLP_BARRIER, BC_BARRIER);
    }

    // @004: Vertikale Barriere im linken Drittel des Spielfelds
    barrier_length = 10 + rand() % 6; // Länge zwischen 10 und 15
    x = aboard->last_col / 3; // Position im linken Drittel
    for (i = 0; i < barrier_length; i++) {
        y = rand() % (aboard->last_row + 1); // Zufällige y-Position
        placeItem(aboard, y, x, SYMBOL_BARRIER, COLP_BARRIER, BC_BARRIER);
    }

    // @005: Vertikale Barriere im rechten Drittel des Spielfelds
    barrier_length = 10 + rand() % 6; // Länge zwischen 10 und 15
    x = 2 * (aboard->last_col / 3); // Position im rechten Drittel
    for (i = 0; i < barrier_length; i++) {
        y = rand() % (aboard->last_row + 1); // Zufällige y-Position
        placeItem(aboard, y, x, SYMBOL_BARRIER, COLP_BARRIER, BC_BARRIER);
    }

    // @006: Futterbrocken auf dem Spielfeld platzieren
    // Platzierungen: 2x FOOD_1, 4x FOOD_2, 4x FOOD_3
    placeItem(aboard, 3, 3, SYMBOL_FOOD_1, COLP_FOOD_1, BC_FOOD_1); // Beispiel
    placeItem(aboard, 5, 7, SYMBOL_FOOD_1, COLP_FOOD_1, BC_FOOD_1); // FOOD_1 (2. Stück)
    placeItem(aboard, 10, 10, SYMBOL_FOOD_2, COLP_FOOD_2, BC_FOOD_2);
    placeItem(aboard, 12, 12, SYMBOL_FOOD_2, COLP_FOOD_2, BC_FOOD_2);
    placeItem(aboard, 8, 8, SYMBOL_FOOD_2, COLP_FOOD_2, BC_FOOD_2);
    placeItem(aboard, 6, 6, SYMBOL_FOOD_2, COLP_FOOD_2, BC_FOOD_2); // FOOD_2 (4 Stück)
    placeItem(aboard, 4, 14, SYMBOL_FOOD_3, COLP_FOOD_3, BC_FOOD_3);
    placeItem(aboard, 7, 16, SYMBOL_FOOD_3, COLP_FOOD_3, BC_FOOD_3);
    placeItem(aboard, 11, 3, SYMBOL_FOOD_3, COLP_FOOD_3, BC_FOOD_3);
    placeItem(aboard, 9, 5, SYMBOL_FOOD_3, COLP_FOOD_3, BC_FOOD_3); // FOOD_3 (4 Stück)

    // Anzahl der Futterbrocken initialisieren
    aboard->food_items = 10; // Muss mit der Anzahl übereinstimmen

    return RES_OK;
}


























































