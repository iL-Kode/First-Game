#ifndef MAP_H
#define MAP_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <map>

/**
 * @brief Defines the Map class for tile-based rendering
 */
class Map {
public:
    /**
     * @details Loads tile textures and map data from png and txt files then renders the map
     * @param tileSize Size of the tiles in pixels
     */
    Map(int tileSize = 256);
    
    /**
     * @brief Loads tile textures
     */
    void loadTiles(const std::string& tileFolder);
    /**
     * @biref loads map layout from a text file
     * @param path to map
     */
    void loadMap(const std::string& mapFile);
    void draw(sf::RenderWindow& window) const;
    
private:
    int tileSize;
    std::map<int, sf::Texture> tileTextures;
    std::vector<std::vector<int>> mapData;
};

#endif
