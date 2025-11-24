#include "tetrisgame.h"
#include "object.h"
#include <algorithm>
#include <random>
#include <glm/glm.hpp>

TetrisGame::TetrisGame(int width, int height)
    : gridWidth(width), gridHeight(height), fallTime(1.0f), lastFallTime(0.0f), gameOver(false) {

    grid.resize(gridHeight, std::vector<int>(gridWidth, 0));
    currentPiece = createRandomTetromino();
    nextPiece = createRandomTetromino();
}

Tetromino TetrisGame::createRandomTetromino() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> typeDist(0, 6);


    std::vector<glm::vec3> colors = {
        glm::vec3(0.0f, 0.8f, 1.0f),
        glm::vec3(1.0f, 0.9f, 0.0f),
        glm::vec3(0.8f, 0.0f, 0.8f),
        glm::vec3(0.0f, 0.9f, 0.2f),
        glm::vec3(1.0f, 0.2f, 0.2f),
        glm::vec3(0.0f, 0.4f, 1.0f),
        glm::vec3(1.0f, 0.5f, 0.0f)
    };

    Tetromino piece;
    piece.type = static_cast<TetrominoType>(typeDist(gen));
    piece.color = colors[static_cast<int>(piece.type)];
    piece.position = glm::vec3(gridWidth / 2 - 2, gridHeight - 1, 0);

    switch(piece.type) {
    case TetrominoType::I:
        piece.blocks = {{0,0,0}, {1,0,0}, {2,0,0}, {3,0,0}};
        break;
    case TetrominoType::O:
        piece.blocks = {{0,0,0}, {1,0,0}, {0,1,0}, {1,1,0}};
        break;
    case TetrominoType::T:
        piece.blocks = {{1,0,0}, {0,1,0}, {1,1,0}, {2,1,0}};
        break;
    case TetrominoType::S:
        piece.blocks = {{1,0,0}, {2,0,0}, {0,1,0}, {1,1,0}};
        break;
    case TetrominoType::Z:
        piece.blocks = {{0,0,0}, {1,0,0}, {1,1,0}, {2,1,0}};
        break;
    case TetrominoType::J:
        piece.blocks = {{0,0,0}, {0,1,0}, {1,1,0}, {2,1,0}};
        break;
    case TetrominoType::L:
        piece.blocks = {{2,0,0}, {0,1,0}, {1,1,0}, {2,1,0}};
        break;
    }

    return piece;
}

bool TetrisGame::isValidPosition(const Tetromino& piece) {
    for(const auto& block : piece.blocks) {
        glm::vec3 worldPos = piece.position + block;


        if(worldPos.x < 0 || worldPos.x >= gridWidth ||
            worldPos.y < 0 || worldPos.z != 0) {
            return false;
        }


        if(worldPos.y < gridHeight && grid[worldPos.y][worldPos.x] != 0) {
            return false;
        }
    }
    return true;
}

void TetrisGame::update(float deltaTime) {
    if(gameOver) return;

    lastFallTime += deltaTime;

    if(lastFallTime >= fallTime) {

        Tetromino testPiece = currentPiece;
        testPiece.position.y -= 1;

        if(isValidPosition(testPiece)) {
            currentPiece = testPiece;
        } else {
            lockPiece();
            clearLines();
            currentPiece = nextPiece;
            nextPiece = createRandomTetromino();


            if(!isValidPosition(currentPiece)) {
                gameOver = true;
            }
        }

        lastFallTime = 0.0f;
    }
}

void TetrisGame::lockPiece() {
    for(const auto& block : currentPiece.blocks) {
        glm::vec3 worldPos = currentPiece.position + block;

        if(worldPos.y < gridHeight) {
            grid[worldPos.y][worldPos.x] = 1;
        }
    }
}

void TetrisGame::clearLines() {
    for(int y = 0; y < gridHeight; y++) {
        bool lineComplete = true;
        for(int x = 0; x < gridWidth; x++) {
            if(grid[y][x] == 0) {
                lineComplete = false;
                break;
            }
        }

        if(lineComplete) {

            for(int ny = y; ny < gridHeight - 1; ny++) {
                grid[ny] = grid[ny + 1];
            }
            grid[gridHeight - 1] = std::vector<int>(gridWidth, 0);
        }
    }
}

void TetrisGame::moveLeft() {
    Tetromino testPiece = currentPiece;
    testPiece.position.x -= 1;
    if(isValidPosition(testPiece)) {
        currentPiece = testPiece;
    }
}

void TetrisGame::moveRight() {
    Tetromino testPiece = currentPiece;
    testPiece.position.x += 1;
    if(isValidPosition(testPiece)) {
        currentPiece = testPiece;
    }
}

void TetrisGame::moveDown() {
    Tetromino testPiece = currentPiece;
    testPiece.position.y -= 1;
    if(isValidPosition(testPiece)) {
        currentPiece = testPiece;
    }
}

void TetrisGame::rotate() {
    Tetromino testPiece = currentPiece;


    glm::vec3 pivot = testPiece.blocks[0];

    for(auto& block : testPiece.blocks) {

        glm::vec3 relative = block - pivot;

        float temp = relative.x;
        relative.x = -relative.y;
        relative.y = temp;

        block = pivot + relative;
    }

    if(isValidPosition(testPiece)) {
        currentPiece = testPiece;
    } else {

        testPiece.position.x += 1;
        if(isValidPosition(testPiece)) {
            currentPiece = testPiece;
        } else {
            testPiece.position.x -= 2;
            if(isValidPosition(testPiece)) {
                currentPiece = testPiece;
            }
        }
    }
}

std::vector<glm::vec3> TetrisGame::createCubeVertices(const glm::vec3& position) {
    float x = position.x, y = position.y, z = position.z;

    return {

        {x, y, z}, {x+1, y, z}, {x+1, y+1, z},
        {x, y, z}, {x+1, y+1, z}, {x, y+1, z},


        {x+1, y, z-1}, {x, y, z-1}, {x, y+1, z-1},
        {x+1, y, z-1}, {x, y+1, z-1}, {x+1, y+1, z-1},


        {x, y, z-1}, {x, y, z}, {x, y+1, z},
        {x, y, z-1}, {x, y+1, z}, {x, y+1, z-1},


        {x+1, y, z}, {x+1, y, z-1}, {x+1, y+1, z-1},
        {x+1, y, z}, {x+1, y+1, z-1}, {x+1, y+1, z},


        {x, y+1, z}, {x+1, y+1, z}, {x+1, y+1, z-1},
        {x, y+1, z}, {x+1, y+1, z-1}, {x, y+1, z-1},

        // Face bas
        {x, y, z-1}, {x+1, y, z-1}, {x+1, y, z},
        {x, y, z-1}, {x+1, y, z}, {x, y, z}
    };
}

std::vector<Object*> TetrisGame::createRenderingObjects() {
    std::vector<Object*> objects;


    glm::vec3 frameColor = glm::vec3(0.8f, 0.6f, 0.2f);


    for(int x = 0; x < gridWidth; x++) {
        auto vertices = createCubeVertices(glm::vec3(x, -1, 0));
        Object* cube = new Object(vertices);
        cube->color = frameColor;
        objects.push_back(cube);
    }


    for(int y = -1; y < gridHeight; y++) {
        auto vertices = createCubeVertices(glm::vec3(-1, y, 0));
        Object* cube = new Object(vertices);
        cube->color = frameColor;
        objects.push_back(cube);
    }


    for(int y = -1; y < gridHeight; y++) {
        auto vertices = createCubeVertices(glm::vec3(gridWidth, y, 0));
        Object* cube = new Object(vertices);
        cube->color = frameColor;
        objects.push_back(cube);
    }


    for(int y = 0; y < gridHeight; y++) {
        for(int x = 0; x < gridWidth; x++) {
            if(grid[y][x] != 0) {
                auto vertices = createCubeVertices(glm::vec3(x, y, 0));
                Object* cube = new Object(vertices);
                cube->color = glm::vec3(0.7f, 0.7f, 0.7f);
                objects.push_back(cube);
            }
        }
    }


    for(const auto& block : currentPiece.blocks) {
        glm::vec3 worldPos = currentPiece.position + block;
        auto vertices = createCubeVertices(worldPos);
        Object* cube = new Object(vertices);
        cube->color = currentPiece.color;
        objects.push_back(cube);
    }

    return objects;
}
