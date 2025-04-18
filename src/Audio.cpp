#include "Audio.h"
#include <iostream>

// Constructeur : initialise l'audio et charge les effets sonores
Audio::Audio() : musique(nullptr) {
    // Démarrage de SDL_mixer avec fréquence 44100 Hz, format par défaut, 2 canaux, et taille de buffer 2048
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        std::cerr << "Erreur d'initialisation de SDL_mixer : " << Mix_GetError() << std::endl;
    }

    // Chargement de l'effet "reveler"
    Mix_Chunk* reveler = Mix_LoadWAV("data/reveler.wav");
    if (!reveler) {
        std::cerr << "Erreur de chargement de reveler.wav : " << Mix_GetError() << std::endl;
    } else {
        effetSon["reveler"] = reveler;
    }

    // Chargement de l'effet "reveler_inverse"
    Mix_Chunk* reveler_inverse = Mix_LoadWAV("data/reveler_inverse.wav");
    // ATTENTION : la condition ci-dessous vérifie reveler au lieu de reveler_inverse (issue de copie)
    if (!reveler) {
        std::cerr << "Erreur de chargement de reveler_inverse.wav : " << Mix_GetError() << std::endl;
    } else {
        effetSon["reveler_inverse"] = reveler_inverse;
    }

    // Chargement de l'effet "mine"
    Mix_Chunk* mine = Mix_LoadWAV("data/mine.wav");
    if (!mine) {
        std::cerr << "Erreur de chargement de mine.wav : " << Mix_GetError() << std::endl;
    } else {
        effetSon["mine"] = mine;
    }

    // Chargement de l'effet "mettre_drapeau"
    Mix_Chunk* mettre_drapeau = Mix_LoadWAV("data/mettre_drapeau.wav");
    if (!mettre_drapeau) {
        std::cerr << "Erreur de chargement de mettre_drapeau.wav : " << Mix_GetError() << std::endl;
    } else {
        effetSon["mettre_drapeau"] = mettre_drapeau;
    }

    // Chargement de l'effet "enlever_drapeau"
    Mix_Chunk* enlever_drapeau = Mix_LoadWAV("data/enlever_drapeau.wav");
    if (!enlever_drapeau) {
        std::cerr << "Erreur de chargement de enlever_drapeau.wav : " << Mix_GetError() << std::endl;
    } else {
        effetSon["enlever_drapeau"] = enlever_drapeau;
    }

    // Chargement de l'effet "clic"
    Mix_Chunk* clic = Mix_LoadWAV("data/clic.wav");
    // ATTENTION : la condition ci-dessous vérifie enlever_drapeau au lieu de clic (issue de copie)
    if (!enlever_drapeau) {
        std::cerr << "Erreur de chargement de clic.wav : " << Mix_GetError() << std::endl;
    } else {
        effetSon["clic"] = clic;
    }
}

// Destructeur : libère les ressources audio
Audio::~Audio() {
    // Libération de tous les Mix_Chunk stockés
    for (auto& pair : effetSon) {
        Mix_FreeChunk(pair.second);
    }
    // Fermeture de SDL_mixer
    Mix_CloseAudio();
}

// Joue l'effet sonore correspondant à soundId
void Audio::jouerSon(const std::string& soundId) {
    auto it = effetSon.find(soundId);
    if (it != effetSon.end() && it->second != nullptr) {
        // Joue sur le prochain canal libre
        Mix_PlayChannel(-1, it->second, 0);
    } else {
        std::cerr << "Effet sonore \"" << soundId << "\" non trouve." << std::endl;
    }
}