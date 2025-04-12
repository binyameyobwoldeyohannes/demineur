#include "Audio.h"
#include <iostream>

Audio::Audio() : musique(nullptr) {
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        std::cerr << "Erreur d'initialisation de SDL_mixer : " << Mix_GetError() << std::endl;
    }

    Mix_Chunk* reveler = Mix_LoadWAV("data/reveler.wav");
    if (!reveler) {
        std::cerr << "Erreur de chargement de reveler.wav : " << Mix_GetError() << std::endl;
    } else {
        effetSon["reveler"] = reveler;
    }

    Mix_Chunk* reveler_inverse = Mix_LoadWAV("data/reveler_inverse.wav");
    if (!reveler) {
        std::cerr << "Erreur de chargement de reveler_inverse.wav : " << Mix_GetError() << std::endl;
    } else {
        effetSon["reveler_inverse"] = reveler_inverse;
    }

    Mix_Chunk* mine = Mix_LoadWAV("data/mine.wav");
    if (!mine) {
        std::cerr << "Erreur de chargement de mine.wav : " << Mix_GetError() << std::endl;
    } else {
        effetSon["mine"] = mine;
    }

    Mix_Chunk* mettre_drapeau = Mix_LoadWAV("data/mettre_drapeau.wav");
    if (!mettre_drapeau) {
        std::cerr << "Erreur de chargement de mettre_drapeau.wav : " << Mix_GetError() << std::endl;
    } else {
        effetSon["mettre_drapeau"] = mettre_drapeau;
    }

    Mix_Chunk* enlever_drapeau = Mix_LoadWAV("data/enlever_drapeau.wav");
    if (!enlever_drapeau) {
        std::cerr << "Erreur de chargement de enlever_drapeau.wav : " << Mix_GetError() << std::endl;
    } else {
        effetSon["enlever_drapeau"] = enlever_drapeau;
    }

    Mix_Chunk* clic = Mix_LoadWAV("data/clic.wav");
    if (!enlever_drapeau) {
        std::cerr << "Erreur de chargement de clic.wav : " << Mix_GetError() << std::endl;
    } else {
        effetSon["clic"] = clic;
    }


}

Audio::~Audio() {
    for (auto& pair : effetSon) {
        Mix_FreeChunk(pair.second); // Libération des sons
    }
    Mix_CloseAudio();
}

void Audio::jouerSon(const std::string& soundId) {
    auto it = effetSon.find(soundId);
    if (it != effetSon.end() && it->second != nullptr) {
        Mix_PlayChannel(-1, it->second, 0);
    } else {
        std::cerr << "Effet sonore \"" << soundId << "\" non trouve." << std::endl;
    }
}


