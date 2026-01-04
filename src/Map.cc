#include "Map.h"
#include <fstream>
#include <sstream>
#include <iostream>

Map::Map(int tileSize) : tileSize(tileSize) {}

/**
 * @brief load in png tiles 
 */
void Map::loadTiles(const std::string& tileFolder) {
    for (int i = 1; i <= 9; ++i) {
        sf::Texture texture;
        std::string filename = tileFolder + "/" + std::to_string(i) + ".png";
        
        tileTextures[i] = texture;
    }
}

/**
 * @brief using the text file choose the right tiles based on number
 */
void Map::loadMap(const std::string& mapFile) {
    std::ifstream file(mapFile);
    
    mapData.clear();
    std::string line;
    
    while (std::getline(file, line)) {
        std::vector<int> row;
        std::stringstream ss(line);
        int tileId;
        
        while (ss >> tileId) {
            row.push_back(tileId);
        }
        
        if (!row.empty()) {
            mapData.push_back(row);
        }
    }
    
    file.close();
}

/**
 * @brief draws the map created by the tiles with the text file
 */
void Map::draw(sf::RenderWindow& window) const {
    for (size_t y = 0; y < mapData.size(); ++y) {
        for (size_t x = 0; x < mapData[y].size(); ++x) {
            int tileId = mapData[y][x];
            
            if (tileId == 0 || tileTextures.find(tileId) == tileTextures.end()) {
                continue;
            }
            
            sf::Sprite tileSprite(tileTextures.at(tileId));
            tileSprite.setPosition(x * tileSize, y * tileSize);
            window.draw(tileSprite);
        }
    }
}
