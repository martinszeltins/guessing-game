#pragma once

#include <glib-object.h>
#include "word-repository.h"

G_BEGIN_DECLS

#define GAME_TYPE_ENGINE (game_engine_get_type())
G_DECLARE_FINAL_TYPE (GameEngine, game_engine, GAME, ENGINE, GObject)

/**
 * GameState:
 * @GAME_STATE_READY: Game is initialized and ready to start
 * @GAME_STATE_PLAYING: Game is in progress, waiting for user input
 * @GAME_STATE_WON: User has guessed the word correctly
 * @GAME_STATE_LOST: User has made an incorrect guess
 *
 * Represents the current state of the guessing game.
 * This follows the State Pattern concept.
 */
typedef enum {
    GAME_STATE_READY,
    GAME_STATE_PLAYING,
    GAME_STATE_WON,
    GAME_STATE_LOST
} GameState;

/**
 * GameEngine:
 *
 * Core game logic engine that manages the guessing game state and rules.
 * This class follows the Single Responsibility Principle - it only
 * handles game logic, not UI or data storage concerns.
 *
 * It uses Dependency Injection to receive its WordRepository,
 * following the Dependency Inversion Principle.
 */

GameEngine*  game_engine_new                (WordRepository *word_repository);
void         game_engine_start_new_game     (GameEngine *self);
void         game_engine_update_guess       (GameEngine *self, const char *current_guess);
void         game_engine_submit_guess       (GameEngine *self);
void         game_engine_reset              (GameEngine *self);

/* Getters */
GameState    game_engine_get_state          (GameEngine *self);
const char*  game_engine_get_target_word    (GameEngine *self);
const char*  game_engine_get_current_guess  (GameEngine *self);
const char*  game_engine_get_result_message (GameEngine *self);

G_END_DECLS
