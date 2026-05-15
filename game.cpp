#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <time.h>
#include <cmath>
#include <string>
#include <fstream>
#include <iostream>

using namespace sf;
using namespace std;

// Constants for game setup
const int GRID_HEIGHT = 25;
const int GRID_WIDTH = 40;
const int TILE_SIZE = 18;
const int UI_HEIGHT = 100;
const int MAX_ENEMIES = 20;  // Maximum number of enemies
const int MAX_SCORES = 10;   // Maximum number of scores to track

// Game grid values
// 0 = empty, 1 = filled, 2 = player1 trail, 3 = player2 trail, -1 = temp for flood fill
int gameGrid[GRID_HEIGHT][GRID_WIDTH] = {0};

// Global game state
struct GameState {
    // Player 1 state
    int player1X, player1Y;
    int player1Dx, player1Dy;
    int player1PrevX, player1PrevY;
    int player1Score;
    int player1Moves;
    int player1Powerups;
    int player1PowerupTarget;
    Sound player1Sound;

    // Player 2 state
    int player2X, player2Y;
    int player2Dx, player2Dy;
    int player2PrevX, player2PrevY;
    int player2Score;
    int player2Moves;
    int player2Powerups;
    int player2PowerupTarget;
    Sound player2Sound;

    // Enemy state
    float enemyX[MAX_ENEMIES];
    float enemyY[MAX_ENEMIES];
    float enemyDx[MAX_ENEMIES];
    float enemyDy[MAX_ENEMIES];
    int enemyCount;

    // High scores
    string playerTags[MAX_SCORES];
    int scores[MAX_SCORES];
    int scoreCount;
};

// Global game state instance
GameState gameState;

// Function declarations
void initializeGame(RenderWindow& window, Sprite& background, int level, bool& twoPlayers,
                   Texture& tileTexture, SoundBuffer& effectBuffer);
void updateEnemies();
void handlePlayerMovement(bool isPlayer1);
void floodFill(int y, int x);
void checkAreaCapture(bool isPlayer1);
bool isGameOver(bool twoPlayers);
void displayMainMenu(RenderWindow& window, Sprite& background, Font& font, bool& twoPlayers);
void displayDifficultySelect(RenderWindow& window, Sprite& background, Font& font, int& level);
void displayGameResults(RenderWindow& window, int gameTime, Sprite& background, Font& font, bool& replay, bool twoPlayers);
void sortScores();
void saveHighScores(int player1Score, int player2Score, bool twoPlayers);
void centerTextInButton(Text& text, const RectangleShape& button);

// Main function
int main() {
    // Initialize random number generator
    srand(static_cast<unsigned int>(time(nullptr)));
    
    // Create game window
    RenderWindow window(VideoMode(GRID_WIDTH * TILE_SIZE, GRID_HEIGHT * TILE_SIZE + UI_HEIGHT * 2), "Xonix Game!");
    window.setFramerateLimit(60);
    
    // Load font
    Font font;
    if (!font.loadFromFile("arial.ttf")) {
        cerr << "Failed to load font!" << endl;
        return -1;
    }
    
    // Load textures
    Texture tileTexture, enemyTexture, gameOverTexture, backgroundTexture;
    if (!tileTexture.loadFromFile("images/tiles.png") ||
        !enemyTexture.loadFromFile("images/enemy.png") ||
        !gameOverTexture.loadFromFile("images/gameover.png") ||
        !backgroundTexture.loadFromFile("images/B.jpeg")) {
        cerr << "Failed to load textures!" << endl;
        return -1;
    }
    
    // Create sprites
    Sprite background(backgroundTexture);
    background.setScale(
        float(window.getSize().x) / backgroundTexture.getSize().x,
        float(window.getSize().y) / backgroundTexture.getSize().y
    );
    
    Sprite tileSprite(tileTexture);
    Sprite enemySprite(enemyTexture);
    enemySprite.setOrigin(20, 20);
    
    // Load sounds
    Music gameMusic;
    if (!gameMusic.openFromFile("Music.ogg")) {
        cerr << "Failed to load music!" << endl;
        return -1;
    }
    gameMusic.setLoop(true);
    gameMusic.play();
    
    SoundBuffer effectBuffer;
    if (!effectBuffer.loadFromFile("Effect.wav")) {
        cerr << "Failed to load sound effect!" << endl;
        return -1;
    }
    
    // Game variables
    bool twoPlayers = false;
    int level = 1;
    bool replay = false;
    
    // Game loop
    do {
        // Display main menu
        displayMainMenu(window, background, font, twoPlayers);
        
        // Display difficulty selection
        displayDifficultySelect(window, background, font, level);
        
        // Initialize game
        initializeGame(window, background, level, twoPlayers, tileTexture, effectBuffer);
        
        // Timers
        Clock gameClock;
        Clock deltaClock;
        float timer = 0;
        float powerupTimer = 3.0f;
        float difficultyTimer = 0;
        bool gameOver = false;
        
        // Main game loop
        while (window.isOpen() && !gameOver) {
            float deltaTime = deltaClock.restart().asSeconds();
            timer += deltaTime;
            powerupTimer += deltaTime;
            difficultyTimer += deltaTime;
            int gameTime = gameClock.getElapsedTime().asSeconds();
            
            // Process events
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) {
                    window.close();
                }
                else if (event.type == Event::KeyPressed) {
                    if (event.key.code == Keyboard::Escape) {
                        window.close();
                    }
                }
            }
            
            // Process input for player 1
            if (Keyboard::isKeyPressed(Keyboard::Left)) {
                gameState.player1Dx = -1;
                gameState.player1Dy = 0;
            }
            else if (Keyboard::isKeyPressed(Keyboard::Right)) {
                gameState.player1Dx = 1;
                gameState.player1Dy = 0;
            }
            else if (Keyboard::isKeyPressed(Keyboard::Up)) {
                gameState.player1Dx = 0;
                gameState.player1Dy = -1;
            }
            else if (Keyboard::isKeyPressed(Keyboard::Down)) {
                gameState.player1Dx = 0;
                gameState.player1Dy = 1;
            }
            
            // Process input for player 2 (if two players)
            if (twoPlayers) {
                if (Keyboard::isKeyPressed(Keyboard::A)) {
                    gameState.player2Dx = -1;
                    gameState.player2Dy = 0;
                }
                else if (Keyboard::isKeyPressed(Keyboard::D)) {
                    gameState.player2Dx = 1;
                    gameState.player2Dy = 0;
                }
                else if (Keyboard::isKeyPressed(Keyboard::W)) {
                    gameState.player2Dx = 0;
                    gameState.player2Dy = -1;
                }
                else if (Keyboard::isKeyPressed(Keyboard::S)) {
                    gameState.player2Dx = 0;
                    gameState.player2Dy = 1;
                }
            }
            
            // Update game state
            handlePlayerMovement(true);
            if (twoPlayers) {
                handlePlayerMovement(false);
            }
            updateEnemies();
            
            // Check for area capture
            checkAreaCapture(true);
            if (twoPlayers) {
                checkAreaCapture(false);
            }
            
            // Check for game over
            gameOver = isGameOver(twoPlayers);
            
            // Draw everything
            window.clear();
            window.draw(background);
            
            // Draw grid
            for (int i = 0; i < GRID_HEIGHT; i++) {
                for (int j = 0; j < GRID_WIDTH; j++) {
                    if (gameGrid[i][j] > 0) {
                        tileSprite.setPosition(j * TILE_SIZE, i * TILE_SIZE);
                        tileSprite.setTextureRect(IntRect((gameGrid[i][j] - 1) * TILE_SIZE, 0, TILE_SIZE, TILE_SIZE));
                        window.draw(tileSprite);
                    }
                }
            }
            
            // Draw enemies
            for (int i = 0; i < gameState.enemyCount; i++) {
                enemySprite.setPosition(gameState.enemyX[i], gameState.enemyY[i]);
                window.draw(enemySprite);
            }
            
            // Draw UI
            Text scoreText;
            scoreText.setFont(font);
            scoreText.setCharacterSize(20);
            scoreText.setFillColor(Color::White);
            
            // Player 1 score
            scoreText.setString("Player 1: " + to_string(gameState.player1Score));
            scoreText.setPosition(10, GRID_HEIGHT * TILE_SIZE + 10);
            window.draw(scoreText);
            
            // Player 2 score (if two players)
            if (twoPlayers) {
                scoreText.setString("Player 2: " + to_string(gameState.player2Score));
                scoreText.setPosition(10, GRID_HEIGHT * TILE_SIZE + 40);
                window.draw(scoreText);
            }
            
            // Game time
            scoreText.setString("Time: " + to_string(gameTime));
            scoreText.setPosition(window.getSize().x - 150, GRID_HEIGHT * TILE_SIZE + 10);
            window.draw(scoreText);
            
            window.display();
        }
        
        // Display game results
        displayGameResults(window, gameClock.getElapsedTime().asSeconds(), background, font, replay, twoPlayers);
        
    } while (replay);
    
    return 0;
}

// Function implementations
void initializeGame(RenderWindow& window, Sprite& background, int level, bool& twoPlayers,
                   Texture& tileTexture, SoundBuffer& effectBuffer) {
    // Reset game grid
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            gameGrid[i][j] = 0;
        }
    }
    
    // Initialize player 1
    gameState.player1X = GRID_WIDTH / 4;
    gameState.player1Y = GRID_HEIGHT / 2;
    gameState.player1Dx = 0;
    gameState.player1Dy = 0;
    gameState.player1PrevX = gameState.player1X;
    gameState.player1PrevY = gameState.player1Y;
    gameState.player1Score = 0;
    gameState.player1Moves = 0;
    gameState.player1Powerups = 0;
    gameState.player1PowerupTarget = 1000;
    gameState.player1Sound.setBuffer(effectBuffer);
    
    // Initialize player 2 if two players
    if (twoPlayers) {
        gameState.player2X = 3 * GRID_WIDTH / 4;
        gameState.player2Y = GRID_HEIGHT / 2;
        gameState.player2Dx = 0;
        gameState.player2Dy = 0;
        gameState.player2PrevX = gameState.player2X;
        gameState.player2PrevY = gameState.player2Y;
        gameState.player2Score = 0;
        gameState.player2Moves = 0;
        gameState.player2Powerups = 0;
        gameState.player2PowerupTarget = 1000;
        gameState.player2Sound.setBuffer(effectBuffer);
    }
    
    // Initialize enemies based on level
    gameState.enemyCount = 5 + level * 2;
    for (int i = 0; i < gameState.enemyCount; i++) {
        gameState.enemyX[i] = rand() % (GRID_WIDTH * TILE_SIZE);
        gameState.enemyY[i] = rand() % (GRID_HEIGHT * TILE_SIZE);
        float angle = rand() % 360 * 3.14159f / 180;
        gameState.enemyDx[i] = cos(angle) * (2 + level);
        gameState.enemyDy[i] = sin(angle) * (2 + level);
    }
}

void handlePlayerMovement(bool isPlayer1) {
    int& x = isPlayer1 ? gameState.player1X : gameState.player2X;
    int& y = isPlayer1 ? gameState.player1Y : gameState.player2Y;
    int& dx = isPlayer1 ? gameState.player1Dx : gameState.player2Dx;
    int& dy = isPlayer1 ? gameState.player1Dy : gameState.player2Dy;
    int& prevX = isPlayer1 ? gameState.player1PrevX : gameState.player2PrevX;
    int& prevY = isPlayer1 ? gameState.player1PrevY : gameState.player2PrevY;
    int& moves = isPlayer1 ? gameState.player1Moves : gameState.player2Moves;
    
    if (dx != 0 || dy != 0) {
        prevX = x;
        prevY = y;
        x += dx;
        y += dy;
        moves++;
        
        // Keep player within bounds
        if (x < 0) x = 0;
        if (x >= GRID_WIDTH) x = GRID_WIDTH - 1;
        if (y < 0) y = 0;
        if (y >= GRID_HEIGHT) y = GRID_HEIGHT - 1;
        
        // Mark trail
        gameGrid[y][x] = isPlayer1 ? 2 : 3;
    }
}

void updateEnemies() {
    for (int i = 0; i < gameState.enemyCount; i++) {
        // Update position
        gameState.enemyX[i] += gameState.enemyDx[i];
        gameState.enemyY[i] += gameState.enemyDy[i];
        
        // Bounce off walls
        if (gameState.enemyX[i] < 0 || gameState.enemyX[i] >= GRID_WIDTH * TILE_SIZE) {
            gameState.enemyDx[i] = -gameState.enemyDx[i];
        }
        if (gameState.enemyY[i] < 0 || gameState.enemyY[i] >= GRID_HEIGHT * TILE_SIZE) {
            gameState.enemyDy[i] = -gameState.enemyDy[i];
        }
    }
}

void floodFill(int y, int x) {
    if (y < 0 || y >= GRID_HEIGHT || x < 0 || x >= GRID_WIDTH) return;
    if (gameGrid[y][x] != 0) return;
    
    gameGrid[y][x] = -1;
    floodFill(y + 1, x);
    floodFill(y - 1, x);
    floodFill(y, x + 1);
    floodFill(y, x - 1);
}

void checkAreaCapture(bool isPlayer1) {
    int playerX = isPlayer1 ? gameState.player1X : gameState.player2X;
    int playerY = isPlayer1 ? gameState.player1Y : gameState.player2Y;
    
    // Check if player has completed a loop
    if (gameGrid[playerY][playerX] == (isPlayer1 ? 2 : 3)) {
        // Flood fill to find captured area
        floodFill(playerY + 1, playerX);
        
        // Count captured cells and update score
        int capturedCells = 0;
        for (int i = 0; i < GRID_HEIGHT; i++) {
            for (int j = 0; j < GRID_WIDTH; j++) {
                if (gameGrid[i][j] == -1) {
                    gameGrid[i][j] = isPlayer1 ? 2 : 3;
                    capturedCells++;
                }
            }
        }
        
        // Update score
        int& score = isPlayer1 ? gameState.player1Score : gameState.player2Score;
        score += capturedCells * 10;
        
        // Play sound
        Sound& sound = isPlayer1 ? gameState.player1Sound : gameState.player2Sound;
        sound.play();
    }
}

bool isGameOver(bool twoPlayers) {
    // Check if any enemy is too close to player
    for (int i = 0; i < gameState.enemyCount; i++) {
        float dx = gameState.enemyX[i] - gameState.player1X * TILE_SIZE;
        float dy = gameState.enemyY[i] - gameState.player1Y * TILE_SIZE;
        if (sqrt(dx * dx + dy * dy) < TILE_SIZE) return true;
        
        if (twoPlayers) {
            dx = gameState.enemyX[i] - gameState.player2X * TILE_SIZE;
            dy = gameState.enemyY[i] - gameState.player2Y * TILE_SIZE;
            if (sqrt(dx * dx + dy * dy) < TILE_SIZE) return true;
        }
    }
    return false;
}

void centerTextInButton(Text& text, const RectangleShape& button) {
    FloatRect textBounds = text.getLocalBounds();
    text.setPosition(
        button.getPosition().x + (button.getSize().x - textBounds.width) / 2,
        button.getPosition().y + (button.getSize().y - textBounds.height) / 2
    );
}

void displayMainMenu(RenderWindow& window, Sprite& background, Font& font, bool& twoPlayers) {
    RectangleShape singlePlayerButton(Vector2f(200, 50));
    RectangleShape twoPlayerButton(Vector2f(200, 50));
    RectangleShape exitButton(Vector2f(200, 50));
    
    singlePlayerButton.setPosition(window.getSize().x / 2 - 100, window.getSize().y / 2 - 60);
    twoPlayerButton.setPosition(window.getSize().x / 2 - 100, window.getSize().y / 2);
    exitButton.setPosition(window.getSize().x / 2 - 100, window.getSize().y / 2 + 60);
    
    Text singlePlayerText("Single Player", font, 20);
    Text twoPlayerText("Two Players", font, 20);
    Text exitText("Exit", font, 20);
    
    centerTextInButton(singlePlayerText, singlePlayerButton);
    centerTextInButton(twoPlayerText, twoPlayerButton);
    centerTextInButton(exitText, exitButton);
    
    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
                return;
            }
            else if (event.type == Event::MouseButtonPressed) {
                Vector2f mousePos(Mouse::getPosition(window));
                if (singlePlayerButton.getGlobalBounds().contains(mousePos)) {
                    twoPlayers = false;
                    return;
                }
                else if (twoPlayerButton.getGlobalBounds().contains(mousePos)) {
                    twoPlayers = true;
                    return;
                }
                else if (exitButton.getGlobalBounds().contains(mousePos)) {
                    window.close();
                    return;
                }
            }
        }
        
        window.clear();
        window.draw(background);
        window.draw(singlePlayerButton);
        window.draw(twoPlayerButton);
        window.draw(exitButton);
        window.draw(singlePlayerText);
        window.draw(twoPlayerText);
        window.draw(exitText);
        window.display();
    }
}

void displayDifficultySelect(RenderWindow& window, Sprite& background, Font& font, int& level) {
    RectangleShape easyButton(Vector2f(200, 50));
    RectangleShape mediumButton(Vector2f(200, 50));
    RectangleShape hardButton(Vector2f(200, 50));
    
    easyButton.setPosition(window.getSize().x / 2 - 100, window.getSize().y / 2 - 60);
    mediumButton.setPosition(window.getSize().x / 2 - 100, window.getSize().y / 2);
    hardButton.setPosition(window.getSize().x / 2 - 100, window.getSize().y / 2 + 60);
    
    Text easyText("Easy", font, 20);
    Text mediumText("Medium", font, 20);
    Text hardText("Hard", font, 20);
    
    centerTextInButton(easyText, easyButton);
    centerTextInButton(mediumText, mediumButton);
    centerTextInButton(hardText, hardButton);
    
    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
                return;
            }
            else if (event.type == Event::MouseButtonPressed) {
                Vector2f mousePos(Mouse::getPosition(window));
                if (easyButton.getGlobalBounds().contains(mousePos)) {
                    level = 1;
                    return;
                }
                else if (mediumButton.getGlobalBounds().contains(mousePos)) {
                    level = 2;
                    return;
                }
                else if (hardButton.getGlobalBounds().contains(mousePos)) {
                    level = 3;
                    return;
                }
            }
        }
        
        window.clear();
        window.draw(background);
        window.draw(easyButton);
        window.draw(mediumButton);
        window.draw(hardButton);
        window.draw(easyText);
        window.draw(mediumText);
        window.draw(hardText);
        window.display();
    }
}

void displayGameResults(RenderWindow& window, int gameTime, Sprite& background, Font& font, bool& replay, bool twoPlayers) {
    RectangleShape replayButton(Vector2f(200, 50));
    RectangleShape exitButton(Vector2f(200, 50));
    
    replayButton.setPosition(window.getSize().x / 2 - 100, window.getSize().y / 2);
    exitButton.setPosition(window.getSize().x / 2 - 100, window.getSize().y / 2 + 60);
    
    Text replayText("Play Again", font, 20);
    Text exitText("Exit", font, 20);
    
    centerTextInButton(replayText, replayButton);
    centerTextInButton(exitText, exitButton);
    
    // Save scores
    saveHighScores(gameState.player1Score, gameState.player2Score, twoPlayers);
    
    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
                return;
            }
            else if (event.type == Event::MouseButtonPressed) {
                Vector2f mousePos(Mouse::getPosition(window));
                if (replayButton.getGlobalBounds().contains(mousePos)) {
                    replay = true;
                    return;
                }
                else if (exitButton.getGlobalBounds().contains(mousePos)) {
                    replay = false;
                    return;
                }
            }
        }
        
        window.clear();
        window.draw(background);
        
        // Display scores
        Text scoreText;
        scoreText.setFont(font);
        scoreText.setCharacterSize(30);
        scoreText.setFillColor(Color::White);
        
        string scoreString = "Player 1 Score: " + to_string(gameState.player1Score);
        scoreText.setString(scoreString);
        scoreText.setPosition(window.getSize().x / 2 - scoreText.getLocalBounds().width / 2, window.getSize().y / 2 - 100);
        window.draw(scoreText);
        
        if (twoPlayers) {
            scoreString = "Player 2 Score: " + to_string(gameState.player2Score);
            scoreText.setString(scoreString);
            scoreText.setPosition(window.getSize().x / 2 - scoreText.getLocalBounds().width / 2, window.getSize().y / 2 - 60);
            window.draw(scoreText);
        }
        
        window.draw(replayButton);
        window.draw(exitButton);
        window.draw(replayText);
        window.draw(exitText);
        window.display();
    }
}

void sortScores() {
    for (int i = 0; i < gameState.scoreCount - 1; i++) {
        for (int j = 0; j < gameState.scoreCount - i - 1; j++) {
            if (gameState.scores[j] < gameState.scores[j + 1]) {
                swap(gameState.scores[j], gameState.scores[j + 1]);
                swap(gameState.playerTags[j], gameState.playerTags[j + 1]);
            }
        }
    }
}

void saveHighScores(int player1Score, int player2Score, bool twoPlayers) {
    // Load existing scores
    ifstream file("Top5.txt");
    gameState.scoreCount = 0;
    
    while (file >> gameState.playerTags[gameState.scoreCount] >> gameState.scores[gameState.scoreCount]) {
        gameState.scoreCount++;
    }
    file.close();
    
    // Add new scores
    if (player1Score > 0) {
        gameState.playerTags[gameState.scoreCount] = "Player1";
        gameState.scores[gameState.scoreCount++] = player1Score;
    }
    if (twoPlayers && player2Score > 0) {
        gameState.playerTags[gameState.scoreCount] = "Player2";
        gameState.scores[gameState.scoreCount++] = player2Score;
    }
    
    // Sort scores
    sortScores();
    
    // Keep only top 5
    if (gameState.scoreCount > MAX_SCORES) {
        gameState.scoreCount = MAX_SCORES;
    }
    
    // Save scores
    ofstream outFile("Top5.txt");
    for (int i = 0; i < gameState.scoreCount; i++) {
        outFile << gameState.playerTags[i] << " " << gameState.scores[i] << endl;
    }
    outFile.close();
} 
