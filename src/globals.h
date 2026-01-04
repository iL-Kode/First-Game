#ifndef GLOBALS_H
#define GLOBALS_H


/** earlier version of texture handling
 * NOT USED!!!
 */

#include <SFML/Graphics.hpp>
#include <map>
#include <string>

inline std::map<std::string, sf::Texture> textures;

inline const sf::Texture& loadTexture(const std::string& filename)
{
    auto it = textures.find(filename);
    if (it != textures.end())
        return it->second;

    sf::Texture texture;
    texture.loadFromFile(filename);
    auto inserted = textures.emplace(filename, std::move(texture));
    return inserted.first->second;
}

#endif
