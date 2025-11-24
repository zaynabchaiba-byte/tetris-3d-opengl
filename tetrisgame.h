#ifndef TETRISGAME_H
#define TETRISGAME_H

#include <vector>
#include <glm/glm.hpp>

class Object;

enum class TetrominoType {
    I, O, T, S, Z, J, L
};

struct Tetromino {
    TetrominoType type;
    std::vector<glm::vec3> blocks;
    glm::vec3 position;
    glm::vec3 color;
};

class TetrisGame {
private:
    std::vector<std::vector<int>> grid;
    Tetromino currentPiece;
    Tetromino nextPiece;
    float fallTime;
    float lastFallTime;
    int gridWidth;
    int gridHeight;
    bool gameOver;

    Tetromino createRandomTetromino();
    bool isValidPosition(const Tetromino& piece);
    void lockPiece();
    void clearLines();

public:
    TetrisGame(int width = 10, int height = 12);
    void update(float deltaTime);
    void moveLeft();
    void moveRight();
    void moveDown();
    void rotate();
    bool isGameOver() const { return gameOver; }

    std::vector<Object*> createRenderingObjects();
    std::vector<glm::vec3> createCubeVertices(const glm::vec3& position);

    const Tetromino& getCurrentPiece() const { return currentPiece; }
    const std::vector<std::vector<int>>& getGrid() const { return grid; }
};

#endif
