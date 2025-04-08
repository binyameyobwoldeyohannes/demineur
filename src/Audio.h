#ifndef AUDIO_H
#define AUDIO_H

#include <SDL2/SDL_mixer.h>
#include <map>
#include <string>

/**
 * @class Audio
 * @brief Gère les effets sonores et la musique pour le jeu.
 *
 * La classe Audio utilise SDL_mixer pour charger et jouer des effets sonores (Mix_Chunk)
 * et une musique de fond (Mix_Music). Chaque son est identifié par une chaîne de caractères.
 */
class Audio {
private:
    std::map<std::string, Mix_Chunk*> effetSon; ///< Dictionnaire associant un identifiant à un effet sonore
    Mix_Music* musique;                         ///< Pointeur vers la musique de fond

public:
    /**
     * @brief Constructeur de la classe Audio.
     *
     * Initialise SDL_mixer, charge les effets sonores et la musique de fond.
     */
    Audio();

    /**
     * @brief Destructeur de la classe Audio.
     *
     * Libère les ressources allouées pour les effets sonores et la musique.
     */
    ~Audio();

    /**
     * @brief Joue l'effet sonore correspondant à l'identifiant fourni.
     *
     * @param soundId Identifiant de l'effet sonore à jouer.
     */
    void jouerSon(const std::string& soundId);

    /**
     * @brief Lance la musique de fond en boucle.
     */
    void jouerMusique();

    /**
     * @brief Arrête la musique de fond.
     */
    void stopMusique();
};

#endif // AUDIO_H
