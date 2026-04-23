#include "TextureManager.h"
#include <iostream>

std::unordered_map<std::string, sf::Texture> TextureManager::textures;

sf::Texture& TextureManager::getTexture(const std::string& fileName) {
    auto found = textures.find(fileName);
    if (found != textures.end()) {
        return found->second;
    }
    sf::Texture texture;
    if (!texture.loadFromFile("files/images/" + fileName)) {
        std::cerr << "Failed to load texture: " << fileName << std::endl;
    }
    textures[fileName] = std::move(texture);
    return textures[fileName];
}

void TextureManager::clear() {
    textures.clear();
}