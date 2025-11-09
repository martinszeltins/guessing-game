/* game-controller.c
 *
 * Copyright 2025 martins
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "game-controller.h"

/**
 * GameController:
 * @game_engine: The core game logic engine
 * @display_setter: Function pointer for updating display label
 * @display_target: Target object for display updates
 * @result_setter: Function pointer for updating result label
 * @result_target: Target object for result updates
 * @button_setter: Function pointer for updating button states
 * @button_target: Target object for button updates
 *
 * Mediates between UI and game logic, following MVC pattern.
 */
struct _GameController
{
    GObject parent_instance;
    
    /* Core dependency */
    GameEngine *game_engine;
    
    /* UI update function pointers (Strategy Pattern) */
    void (*display_setter)(gpointer target, const char *text);
    gpointer display_target;
    
    void (*result_setter)(gpointer target, const char *text);
    gpointer result_target;
    
    void (*button_setter)(gpointer target, gboolean start_sensitive, gboolean guess_sensitive);
    gpointer button_target;
};

enum {
    PROP_0,
    PROP_GAME_ENGINE,
    N_PROPS
};

static GParamSpec *properties[N_PROPS];

G_DEFINE_FINAL_TYPE (GameController, game_controller, G_TYPE_OBJECT)

/* Signal handlers for game engine events */
static void on_game_state_changed (GameEngine *engine, GameState state, GameController *self);
static void on_current_guess_changed (GameEngine *engine, const char *guess, GameController *self);

/* Private helper methods */
static void game_controller_update_ui_for_state (GameController *self, GameState state);

/* GObject implementation */
static void
game_controller_get_property (GObject    *object,
                              guint       prop_id,
                              GValue     *value,
                              GParamSpec *pspec)
{
    GameController *self = GAME_CONTROLLER (object);
    
    switch (prop_id) {
        case PROP_GAME_ENGINE:
            g_value_set_object (value, self->game_engine);
            break;
        default:
            G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
            break;
    }
}

static void
game_controller_set_property (GObject      *object,
                              guint         prop_id,
                              const GValue *value,
                              GParamSpec   *pspec)
{
    GameController *self = GAME_CONTROLLER (object);
    
    switch (prop_id) {
        case PROP_GAME_ENGINE:
            if (self->game_engine) {
                g_signal_handlers_disconnect_by_data (self->game_engine, self);
                g_clear_object (&self->game_engine);
            }
            
            self->game_engine = g_value_dup_object (value);
            
            if (self->game_engine) {
                /* Connect to game engine signals */
                g_signal_connect (self->game_engine, "state-changed",
                                G_CALLBACK (on_game_state_changed), self);
                g_signal_connect (self->game_engine, "current-guess-changed",
                                G_CALLBACK (on_current_guess_changed), self);
            }
            break;
        default:
            G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
            break;
    }
}

static void
game_controller_finalize (GObject *object)
{
    GameController *self = GAME_CONTROLLER (object);
    
    if (self->game_engine) {
        g_signal_handlers_disconnect_by_data (self->game_engine, self);
        g_clear_object (&self->game_engine);
    }
    
    G_OBJECT_CLASS (game_controller_parent_class)->finalize (object);
}

static void
game_controller_class_init (GameControllerClass *klass)
{
    GObjectClass *object_class = G_OBJECT_CLASS (klass);
    
    object_class->get_property = game_controller_get_property;
    object_class->set_property = game_controller_set_property;
    object_class->finalize = game_controller_finalize;
    
    /* Properties */
    properties[PROP_GAME_ENGINE] = 
        g_param_spec_object ("game-engine",
                           "Game Engine",
                           "The game engine to control",
                           GAME_TYPE_ENGINE,
                           G_PARAM_READWRITE | 
                           G_PARAM_CONSTRUCT_ONLY |
                           G_PARAM_STATIC_STRINGS);
    
    g_object_class_install_properties (object_class, N_PROPS, properties);
}

static void
game_controller_init (GameController *self)
{
    /* Initialize with null values */
    self->game_engine = NULL;
    self->display_setter = NULL;
    self->display_target = NULL;
    self->result_setter = NULL;
    self->result_target = NULL;
    self->button_setter = NULL;
    self->button_target = NULL;
}

/* Public API */

/**
 * game_controller_new:
 * @game_engine: (transfer none): The game engine to control
 *
 * Creates a new game controller.
 *
 * Returns: (transfer full): a new #GameController
 */
GameController*
game_controller_new (GameEngine *game_engine)
{
    g_return_val_if_fail (GAME_IS_ENGINE (game_engine), NULL);
    
    return g_object_new (GAME_TYPE_CONTROLLER,
                        "game-engine", game_engine,
                        NULL);
}

/* UI Event Handlers */

/**
 * game_controller_on_start_clicked:
 * @self: a #GameController
 *
 * Handles start button click events.
 */
void
game_controller_on_start_clicked (GameController *self)
{
    g_return_if_fail (GAME_IS_CONTROLLER (self));
    g_return_if_fail (self->game_engine != NULL);
    
    game_engine_start_new_game (self->game_engine);
}

/**
 * game_controller_on_guess_clicked:
 * @self: a #GameController
 *
 * Handles guess button click events.
 */
void
game_controller_on_guess_clicked (GameController *self)
{
    g_return_if_fail (GAME_IS_CONTROLLER (self));
    g_return_if_fail (self->game_engine != NULL);
    
    game_engine_submit_guess (self->game_engine);
}

/**
 * game_controller_on_reset_clicked:
 * @self: a #GameController
 *
 * Handles reset button click events.
 */
void
game_controller_on_reset_clicked (GameController *self)
{
    g_return_if_fail (GAME_IS_CONTROLLER (self));
    g_return_if_fail (self->game_engine != NULL);
    
    game_engine_reset (self->game_engine);
}

/**
 * game_controller_on_input_changed:
 * @self: a #GameController
 * @text: the new input text
 *
 * Handles text input changes in real-time.
 */
void
game_controller_on_input_changed (GameController *self, const char *text)
{
    g_return_if_fail (GAME_IS_CONTROLLER (self));
    g_return_if_fail (self->game_engine != NULL);
    g_return_if_fail (text != NULL);
    
    game_engine_update_guess (self->game_engine, text);
}

/* UI Update Configuration Methods */

/**
 * game_controller_set_display_label:
 * @self: a #GameController
 * @setter: function to call for updating display
 * @target: target object for the setter function
 *
 * Configures how the display label should be updated.
 * This uses the Strategy Pattern to allow different UI implementations.
 */
void
game_controller_set_display_label (GameController *self, 
                                  void (*setter)(gpointer, const char*), 
                                  gpointer target)
{
    g_return_if_fail (GAME_IS_CONTROLLER (self));
    
    self->display_setter = setter;
    self->display_target = target;
}

/**
 * game_controller_set_result_label:
 * @self: a #GameController
 * @setter: function to call for updating result
 * @target: target object for the setter function
 *
 * Configures how the result label should be updated.
 */
void
game_controller_set_result_label (GameController *self,
                                 void (*setter)(gpointer, const char*),
                                 gpointer target)
{
    g_return_if_fail (GAME_IS_CONTROLLER (self));
    
    self->result_setter = setter;
    self->result_target = target;
}

/**
 * game_controller_set_button_sensitivity:
 * @self: a #GameController
 * @setter: function to call for updating button states
 * @target: target object for the setter function
 *
 * Configures how button sensitivity should be updated.
 */
void
game_controller_set_button_sensitivity (GameController *self,
                                       void (*setter)(gpointer, gboolean, gboolean),
                                       gpointer target)
{
    g_return_if_fail (GAME_IS_CONTROLLER (self));
    
    self->button_setter = setter;
    self->button_target = target;
}

/* Signal Handlers */

static void
on_game_state_changed (GameEngine *engine, GameState state, GameController *self)
{
    /* Update result message */
    if (self->result_setter && self->result_target) {
        const char *message = game_engine_get_result_message (engine);
        self->result_setter (self->result_target, message);
    }
    
    /* Update UI elements based on state */
    game_controller_update_ui_for_state (self, state);
}

static void
on_current_guess_changed (GameEngine *engine, const char *guess, GameController *self)
{
    /* Update display label with current guess */
    if (self->display_setter && self->display_target) {
        self->display_setter (self->display_target, guess);
    }
}

/* Private Helper Methods */

static void
game_controller_update_ui_for_state (GameController *self, GameState state)
{
    gboolean start_sensitive = FALSE;
    gboolean guess_sensitive = FALSE;
    
    if (!self->button_setter || !self->button_target) {
        return;
    }
    
    switch (state) {
        case GAME_STATE_READY:
            start_sensitive = TRUE;
            guess_sensitive = FALSE;
            break;
            
        case GAME_STATE_PLAYING:
            start_sensitive = FALSE;
            guess_sensitive = TRUE;
            break;
            
        case GAME_STATE_WON:
        case GAME_STATE_LOST:
            start_sensitive = TRUE;
            guess_sensitive = FALSE;
            break;
            
        default:
            g_warning ("Unknown game state: %d", state);
            break;
    }
    
    self->button_setter (self->button_target, start_sensitive, guess_sensitive);
}
