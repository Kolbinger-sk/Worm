// A simple variant of the game Snake
//
// Used for teaching in classes
//
// Author:
// Franz Regensburger
// Ingolstadt University of Applied Sciences
// (C) 2011
//
// The worm model

#include <curses.h>
#include "worm.h"
#include "board_model.h"
#include "worm_model.h"


// *****************************************************
// Functions concerning the management of the worm data
// *****************************************************

// START WORM_DETAIL
// The following functions all depend on the model of the worm

// Getters
struct pos getWormHeadPos(struct worm* aworm) {
      // Structures are passed by value!
      // -> we return a copy here
      return aworm->wormpos[aworm->headindex];
}


// Initialize the worm
extern enum ResCodes initializeWorm(int len_cur, struct worm* aworm, int len_max,
                                    struct pos headpos, enum WormHeading dir, enum ColorPairs color) {
    // Local variables for loops etc.
    int i = 0;

    // Initialize last usable index to len_max -1
    // theworm_maxindex
    aworm->maxindex = len_max -1;
     // Current last usable index in array. May grow upto maxindex
 aworm->cur_lastindex = len_cur- 1;
    // Initialize headindex
    // theworm_headindex
    aworm->headindex = 0;

    // Mark all elements as unused in the arrays of positions
    // theworm_wormpos_y[] and theworm_wormpos_x[]
    // An unused position in the array is marked
    // with code UNUSED_POS_ELEM
    while (i != WORM_LENGTH) {
      aworm->wormpos[i].y = UNUSED_POS_ELEM;
      aworm->wormpos[i].x = UNUSED_POS_ELEM;
      i++;
    }
    // Initialize position of worms head
    aworm->wormpos[aworm->headindex] = headpos;
    // Initialize the heading of the worm
    setWormHeading(aworm, dir);

    // Initialze color of the worm
    aworm->wcolor = color;

    return RES_OK;
}

// Show the worms's elements on the display
// Simple version
void showWorm(struct board* aboard, struct worm* aworm) {
    // Starte beim Kopfelement und iteriere durch den Ringpuffer
    int index = aworm->headindex;
    do {
        // Bestimme das zu verwendende Symbol basierend auf der Position im Wurm
        chtype symbol;
        if (index == aworm->headindex) {
            // Kopfelement
            symbol = SYMBOL_WORM_HEAD_ELEMENT;
        } else if (index == aworm->cur_lastindex) {
            // Schwanzelement
            symbol = SYMBOL_WORM_TAIL_ELEMENT;
        } else {
            // Inneres Element
            symbol = SYMBOL_WORM_INNER_ELEMENT;
        }

        // Zeichne das aktuelle Wurmelement
        placeItem(aboard,
                  aworm->wormpos[index].y,   // y-Position
                  aworm->wormpos[index].x,   // x-Position
                  BC_USED_BY_WORM,           // Board-Code
                  symbol,                    // Zeichen für das Wurmelement
                  aworm->wcolor);            // Farbe des Wurms

        // Gehe zum vorherigen Element im Ringpuffer
        index = (index - 1 + aworm->cur_lastindex) % aworm->cur_lastindex;

    } while (index != aworm->maxindex); // Wiederhole bis zum Schwanzelement

    // Zeichne das Schwanzelement (um sicherzugehen, dass es korrekt gezeichnet wird)
    placeItem(aboard,
              aworm->wormpos[aworm->maxindex].y,
              aworm->wormpos[aworm->maxindex].x,
              BC_USED_BY_WORM,
              SYMBOL_WORM_TAIL_ELEMENT,
              aworm->wcolor);
}

extern void cleanWormTail(struct worm* aworm, struct board* aboard) {
    int tailindex = 0; //@006

     // Compute tailindex
     tailindex = (aworm->headindex + 1) % WORM_LENGTH; //@007
     // Check the array of worm elements.
     // Is the array element at tailindex already in use?
     // Checking either array theworm_wormpos_y
     // or theworm_wormpos_x is enough.
     if (aworm->wormpos[tailindex].x != UNUSED_POS_ELEM) {
          // YES: place a SYMBOL_FREE_CELL at the tail's position
          placeItem(aboard,
          aworm->wormpos[tailindex].y,
          aworm->wormpos[tailindex].x,
          SYMBOL_FREE_CELL, COLP_FREE_CELL,BC_FREE_CELL);
      }
}

extern void moveWorm(struct board* aboard, struct worm* aworm, enum GameStates* agame_state) {
    struct pos headpos;  
    headpos = aworm->wormpos[aworm->headindex];
    //int headpos.x = aworm->wormpos[aworm->headindex].x;
    //int headpos.y = aworm->wormpos[aworm->headindex].y;
    //int headpos_y = theworm_wormpos_y[theworm_headindex];
    // Get the current position of the worm's head element and
    // Compute and store new head position according to current heading.
    // Do not store the new head position in the array of positions, yet.
    headpos.y += aworm->dy;
    headpos.x += aworm->dx;
    
    
    // Check if we would leave the display if we move the worm's head according
    // to worm's last direction.
    // We are not allowed to leave the display's window.
    if (headpos.x < 0) {
        *agame_state = WORM_OUT_OF_BOUNDS;
<<<<<<< HEAD
    } else if (headpos.x >aboard->last_col) {
        *agame_state = WORM_OUT_OF_BOUNDS;
    } else if (headpos.y < 0) {
        *agame_state = WORM_OUT_OF_BOUNDS;
    } else if (headpos.y >aboard->last_row) {
        *agame_state = WORM_OUT_OF_BOUNDS;
    } else {
        // We will stay within bounds.
        // Check if the worm's head will collide with itself at the new positioni
      extern  bool isInUseByWorm(struct worm* aworm, struct pos new_headpos) 
        if (isInUseByWorm(aworm, headpos)) {
=======
    } else if (headpos.x > aboard->last_col) {
        *agame_state = WORM_OUT_OF_BOUNDS;
    } else if (headpos.y < 0) {
        *agame_state = WORM_OUT_OF_BOUNDS;
    } else if (headpos.y >aboard->last_row ) {
        *agame_state = WORM_OUT_OF_BOUNDS;
    } else {
        // We will stay within bounds.
        // Check if the worm's head will collide with itself at the new position
      extern bool isInUseByWorm(struct worm* aworm, struct pos new_headpos);  
      if (isInUseByWorm(aworm, headpos)) {
>>>>>>> d7b6a73 (W)
           // That's bad: stop game
           *agame_state = WORM_CROSSING;
      }
      }
    // Check the status of *agame_state
    // Go on if nothing bad happened
    if ( *agame_state == WORM_GAME_ONGOING ) {
        // So all is well: we did not hit anything bad and did not leave the
        // window. --> Update the worm structure.
        // Increment theworm_headindex
        // Go round if end of worm is reached (ring buffer)
        aworm->headindex = (aworm->headindex + 1) % WORM_LENGTH;
        // Store new coordinates of head element in worm structure
        aworm->wormpos[aworm->headindex] = headpos;
    }
}
}
 // A simple collision detection
  extern  bool isInUseByWorm(struct worm* aworm, struct pos new_headpos) {
        int i;
        bool collision = false;
        i = aworm->headindex;
        do {
          // Compare the position of the current worm element with the new_headpos
          if (aworm->wormpos[i].x == new_headpos.x && aworm->wormpos[i].y == new_headpos.y) {
          collision = true;
            }
         i = (i-1+WORM_LENGTH) % WORM_LENGTH;
        } while ( i != aworm->headindex &&
        aworm->wormpos[i].x != UNUSED_POS_ELEM);
        // Return what we found out.
        return collision;
}


// Setters
extern void setWormHeading(struct worm* aworm, enum WormHeading dir) {
    switch(dir) {
        case WORM_UP :// User wants up
            aworm->dx=0;
            aworm->dy=-1; //-1 weil ganz oben links 0 0 ist und um sich nach oben zu bewegen muss man die y Koordinate verringern
            break;
        case WORM_DOWN :// User wants down
            aworm->dx=0;
            aworm->dy=+1;
            break;
        case WORM_LEFT      :// User wants left
            aworm->dx=-1;
            aworm->dy=0;
            break;
        case WORM_RIGHT   :// User wants right
            aworm->dx=+1;
            aworm->dy=0;
            break;
    }
}
int getWormLength(struct worm* aworm) {
    return (aworm->headindex - aworm->maxindex + aworm->cur_lastindex) % aworm->cur_lastindex + 1;
}
void growWorm(struct worm* aworm, enum Boni growth) {
    // Sicherstellen, dass der Puffer nicht überschritten wird
    if (aworm->cur_lastindex + growth <= aworm->maxindex) {
        // Wurm verlängern, wenn genügend Platz im Puffer ist
        aworm->cur_lastindex += growth;
    } else {
        // Maximale Grenze setzen, wenn Erweiterung den Puffer überschreiten würde
        aworm->cur_lastindex = aworm->maxindex;
    }
}

// END WORM_DETAIL
// ********************************************************************************************


