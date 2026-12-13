//include libraries
#include <SFML/Graphics.hpp>
#include <sstream>
#include <SFML/Audio.hpp>

//make code easier to type with "using namespace"

using namespace sf;

constexpr float GAME_WIDTH = 1920.0f;
constexpr float GAME_HEIGHT = 1080.0f;

// Function declaration
void updateBranches(int seed);

const int NUM_BRANCHES = 6;
Sprite branches[NUM_BRANCHES];

//Where is player/branch?
// Left or Right
enum class side { LEFT, RIGHT, NONE };
side branchPositions[NUM_BRANCHES];

// this is where the game starts from
int main() 
{
    const float TREE_HORIZONTAL_POSITION = 810;
    const float TREE_VERTICAL_POSITION = 0;

    float frameCounter = 0;

    // Use the active desktop mode and scale the game view to preserve its aspect ratio.
    VideoMode vm = VideoMode::getDesktopMode();

    //create and open a window for the game
    RenderWindow window(vm, "Timber!!!", Style::Fullscreen);

    View gameView(FloatRect(0.0f, 0.0f, GAME_WIDTH, GAME_HEIGHT));
    FloatRect viewport(0.0f, 0.0f, 1.0f, 1.0f);
    const float desktopAspectRatio =
        static_cast<float>(vm.width) / static_cast<float>(vm.height);
    const float gameAspectRatio = GAME_WIDTH / GAME_HEIGHT;

    if (desktopAspectRatio > gameAspectRatio)
    {
        viewport.width = gameAspectRatio / desktopAspectRatio;
        viewport.left = (1.0f - viewport.width) / 2.0f;
    }
    else if (desktopAspectRatio < gameAspectRatio)
    {
        viewport.height = desktopAspectRatio / gameAspectRatio;
        viewport.top = (1.0f - viewport.height) / 2.0f;
    }

    gameView.setViewport(viewport);
    window.setView(gameView);

    //Create a texture to hold a graphic on the gpu
    Texture textureBackground;

    //load a graphic into the texture
    textureBackground.loadFromFile("graphics/background.png");

    //Create a sprite
    Sprite spriteBackground;

    //Attacg the texture to the sprite
    spriteBackground.setTexture(textureBackground);

    //Set the spriteBackground to cover the screen
    spriteBackground.setPosition(0,0);

    // make a tree sprite
    Texture textureTree;
    textureTree.loadFromFile("graphics/tree.png");
    Sprite spriteTree;
    spriteTree.setTexture(textureTree);
    spriteTree.setPosition(TREE_HORIZONTAL_POSITION, TREE_VERTICAL_POSITION);

    //Prepare the bee
    Texture textureBee;
    textureBee.loadFromFile("graphics/bee.png");
    Sprite spriteBee;
    spriteBee.setTexture(textureBee);
    spriteBee.setPosition(2000, 800);

    // is the bee movin' ?
    bool beeActive = false;

    // how fast can the bee fly
    float beeSpeed = 0.0f;

    //make 3 cloud sprites from 1 texture
    Texture textureCloud;

    //load 1 new texture
    textureCloud.loadFromFile("graphics/cloud.png");

    //3 new sprites with the same texture
    Sprite spriteCloud1;
    Sprite spriteCloud2;
    Sprite spriteCloud3;
    spriteCloud1.setTexture(textureCloud);
    spriteCloud2.setTexture(textureCloud);
    spriteCloud3.setTexture(textureCloud);

    //position the clouds on the left of the screen
    //at different heights
    spriteCloud1.setPosition(0,0);
    spriteCloud1.setPosition(0,250);
    spriteCloud1.setPosition(0,500);

    //are the clouds on screen?
    bool cloud1Active = false;
    bool cloud2Active = false;
    bool cloud3Active = false;

    //how fast is each cloud
    float cloud1Speed = 0.0f;
    float cloud2Speed = 0.0f;
    float cloud3Speed = 0.0f;

    // Variables to conroll time
    Clock clock;

    // Timebar
    RectangleShape timeBar;
    float timeBarStartWidth = 400;
    float timeBarHeight = 80;
    timeBar.setSize(Vector2f(timeBarStartWidth, timeBarHeight));
    timeBar.setFillColor(Color::Red);
    timeBar.setPosition((GAME_WIDTH / 2) - timeBarStartWidth / 2, 980);

    Time gameTimeTotal;
    float timeRemaining = 6.0f;
    float timeBarWidthPerSecond = timeBarStartWidth / timeRemaining;

    //Track whether the game is running
    bool paused = true;

    //Draw some text
    int score = 0;

    Text messageText;
    Text scoreText;
    Text fps;
    RectangleShape Background;
    RectangleShape Background2;

    //Choose a font
    Font font;
    font.loadFromFile("fonts/KOMIKAP_.ttf");

    // Set the font to our message
    messageText.setFont(font);
    scoreText.setFont(font);
    fps.setFont(font);

    //Assign the actual message
    messageText.setString("Press Enter to start!");
    scoreText.setString("Score = 0");
    fps.setString("FPS: 0");
    //Make it really big
    messageText.setCharacterSize(75);
    scoreText.setCharacterSize(100);
    fps.setCharacterSize(100);
    //Choose a color
    messageText.setFillColor(Color::White);
    scoreText.setFillColor(Color::White);
    fps.setFillColor(Color::White);

    /// Position the text
    FloatRect textRect = messageText.getLocalBounds();
    messageText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    
    messageText.setPosition(GAME_WIDTH / 2.0f, GAME_HEIGHT / 2.0f);

    scoreText.setPosition(20,20);
    fps.setPosition(1250,20);

    // Prepare 5 branches
    Texture textureBranch;
    textureBranch.loadFromFile("graphics/branch.png");
    // Set the texture for each branch sprite
    for (int i = 0; i < NUM_BRANCHES; i++)
    {
        branches[i].setTexture(textureBranch);
        branches[i].setPosition(-2000, -2000);
        
        //Set the sprites origin to the dead center
        // We can the spin it around without changing its position
        branches[i].setOrigin(220, 20);
    }

    //Prepare the player
    Texture texturePlayer;
    texturePlayer.loadFromFile("graphics/player.png");
    Sprite spritePlayer;
    spritePlayer.setTexture(texturePlayer);
    spritePlayer.setPosition(580, 720);

    // The player starts on the left
    side playerSide = side::LEFT;

    //Prep the gravestone
    Texture textureRIP;
    textureRIP.loadFromFile("graphics/rip.png");
    Sprite spriteRIP;
    spriteRIP.setTexture(textureRIP);
    spriteRIP.setPosition(675, 2000);

    //Prep the axe
    Texture textureAxe;
    textureAxe.loadFromFile("graphics/axe.png");
    Sprite spriteAxe;
    spriteAxe.setTexture(textureAxe);
    spriteAxe.setPosition(700, 830);

    // Line up the axe with the tree
    const float AXE_POSITION_LEFT = 700;
    const float AXE_POSITION_RIGHT = 1075;

    //Prep the flying log
    Texture textureLog;
    textureLog.loadFromFile("graphics/log.png");
    Sprite spriteLog;
    spriteLog.setTexture(textureLog);
    spriteLog.setPosition(810, 720);

    //Some other usesful log variables
    bool logActive = false;
    float logSpeedX = 1000;
    float logSpeedY = -1500;

    //controll the player input
    bool acceptInput = false;

    //Prep the sound
    SoundBuffer chopBuffer;
    chopBuffer.loadFromFile("sound/chop.wav");
    Sound chop;
    chop.setBuffer(chopBuffer);
    SoundBuffer deathBuffer;
    deathBuffer.loadFromFile("sound/death.wav");
    Sound death;
    death.setBuffer(deathBuffer);
    
    //Out of time innit?
    SoundBuffer ootBuffer;
    ootBuffer.loadFromFile("sound/out_of_time.wav");
    Sound outOfTime;
    outOfTime.setBuffer(ootBuffer);


    Background.setSize(Vector2f(scoreText.getLocalBounds().width + 100, scoreText.getLocalBounds().height+50));
    Background.setFillColor(sf::Color(0, 0, 0, 100));

    Background2.setSize(Vector2f(scoreText.getLocalBounds().width + 150, scoreText.getLocalBounds().height+50));
    Background2.setFillColor(sf::Color(0, 0, 0, 100));

    Background.setPosition(scoreText.getPosition().x - 10, scoreText.getPosition().y);
    Background2.setPosition(fps.getPosition().x - 10, fps.getPosition().y);


    while (window.isOpen())
    {
        /*
        ******************************HANDLE THE PLAYERS INPUT******************************
        */

        Event event;
        while  (window.pollEvent(event))
        {
            if (event.type == Event::KeyReleased && !paused)
            {
                //Listen for the key press again
                acceptInput = true;
                
                //hide the axe
                spriteAxe.setPosition(2000, spriteAxe.getPosition().y);
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }

        //Start the game
        if (Keyboard::isKeyPressed(Keyboard::Return))
        {
            paused = false;

            // Reset the time and score
            score = 0;
            timeRemaining = 6;

            // Make all the branches disappear
            for (int i = 1; i < NUM_BRANCHES; i++)
            {
                branchPositions[i] = side::NONE;
            }

            // Make sure the gravestone is hidden
            spriteRIP.setPosition(675, 2000);

            // Move the player into position
            spritePlayer.setPosition(580, 720);

            acceptInput = true;
        }

        //Wrap the players controls to make sure we are accepting input
        if (acceptInput)
        {
            // First handle pressing the right cursor key
            if (Keyboard::isKeyPressed(Keyboard::Right))
            {
                //Make sure the player is on the right
                playerSide = side::RIGHT;

                score++;

                // Add to the amount of time remaining
                timeRemaining += (2/score) + .15;

                spriteAxe.setPosition(AXE_POSITION_RIGHT, spriteAxe.getPosition().y);

                spritePlayer.setPosition(1200, 720);
                // Update the branches
                updateBranches(score);

                // Set the log flyin' to the left innit mate, Bri-ish innit mate?
                spriteLog.setPosition(810, 720);
                logSpeedX = -5000;
                logActive = true;

                acceptInput = false;

                // Play a chop sound
                chop.play();
            }

            // Left now innit?

            if (Keyboard::isKeyPressed(Keyboard::Left))
            {
                //Make sure the player is on the left
                playerSide = side::LEFT;

                score++;

                // Add to the amount of time remaining
                timeRemaining += (2 / score) + .15;

                spriteAxe.setPosition(AXE_POSITION_LEFT, spriteAxe.getPosition().y);

                spritePlayer.setPosition(580, 720);
                // Update the branches
                updateBranches(score);

                // Set the log flyin' to the right innit mate, Bri-ish innit mate?
                spriteLog.setPosition(810, 720);
                logSpeedX = 5000;
                logActive = true;

                acceptInput = false;

                // Play a chop sound
                chop.play();
            }
        }

        /*
        ******************************UPDATE THE SCENE******************************
        */

        if (!paused)
        {

        //measure time
        Time dt = clock.restart();

        //Subtract from the amount of time remaining
        timeRemaining -= dt.asSeconds();
        //size up the time bar
        timeBar.setSize(Vector2f(timeBarWidthPerSecond * timeRemaining, timeBarHeight));
        frameCounter++;
        if (frameCounter >= 500.0f)
        {
            std::stringstream ss2;
            ss2 << "FPS: " << 1.0f / dt.asSeconds();
            fps.setString(ss2.str());
            frameCounter = 0;
        }

        if (timeRemaining <= 0.0f)
        {
            //pause the game
            paused = true;

            //Change the message shown to the player
            messageText.setString("Out of time!!");

            //Reposition the text based on its new size
            FloatRect textRect = messageText.getLocalBounds();
            messageText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
            messageText.setPosition(GAME_WIDTH / 2.0f, GAME_HEIGHT / 2.0f);

            //Play the out of time sound
            outOfTime.play();
        }

        //setup the bee
        if (!beeActive)
        {

            //how fast is the bee
            srand((int)time(0));
            beeSpeed = (rand()%200)+200;

            //how high is the bee
            srand((int)time(0)*10);
            float height = (rand()%500) +500;
            spriteBee.setPosition(2000, height);
            beeActive = true;
        }
        else
        //move the bee
        {
            spriteBee.setPosition(spriteBee.getPosition().x - (beeSpeed * dt.asSeconds()), spriteBee.getPosition().y);

            // Has the bee reached the left-hand edge of the screen?
            if (spriteBee.getPosition().x < -100)
            {
                //set it up ready to be a whole new bee next frame
                beeActive = false;
            }
        }

        // Manage the clouds
        //Cloud 1
        if (!cloud1Active)
        {
            srand((int)time(0) * 10);
            cloud1Speed = rand() % 200;

            //how high is the cloud
            srand((int)time(0) * 10);
            float height = (rand() % 150);
            spriteCloud1.setPosition(-200, height);
            cloud1Active = true;
        }
        else
        {
            spriteCloud1.setPosition(spriteCloud1.getPosition().x + (cloud1Speed * dt.asSeconds()), spriteCloud1.getPosition().y);

            //Has the cloud reached the right edge of the screen?
            if (spriteCloud1.getPosition().x > GAME_WIDTH)
            {
                //Set it up ready to be a whole new cloud next frame
                cloud1Active = false;
            }
        }

        //Cloud 2
        if (!cloud2Active)
        {
            srand((int)time(0) * 20);
            cloud2Speed = rand() % 200;

            //how high is the cloud
            srand((int)time(0) * 20);
            float height = (rand() % 300)-150;
            spriteCloud2.setPosition(-200, height);
            cloud2Active = true;
        }
        else
        {
            spriteCloud2.setPosition(spriteCloud2.getPosition().x + (cloud2Speed * dt.asSeconds()), spriteCloud2.getPosition().y);

            //Has the cloud reached the right edge of the screen?
            if (spriteCloud2.getPosition().x > GAME_WIDTH)
            {
                //Set it up ready to be a whole new cloud next frame
                cloud2Active = false;
            }
        }

        //Cloud 3
        if (!cloud3Active)
        {
            srand((int)time(0) * 30);
            cloud3Speed = rand() % 200;

            //how high is the cloud
            srand((int)time(0) * 20);
            float height = (rand() % 450)-150;
            spriteCloud3.setPosition(-200, height);
            cloud3Active = true;
        }
        else
        {
            spriteCloud3.setPosition(spriteCloud3.getPosition().x + (cloud3Speed * dt.asSeconds()), spriteCloud3.getPosition().y);

            //Has the cloud reached the right edge of the screen?
            if (spriteCloud3.getPosition().x > GAME_WIDTH)
            {
                //Set it up ready to be a whole new cloud next frame
                cloud3Active = false;
            }
        }

        // Update the score text
        std::stringstream ss;
        if (! paused)
        {
            ss << "Score = " << score;
            scoreText.setString(ss.str());
        }

        for (int i=0; i < NUM_BRANCHES; i++)
        {
            float height = i * 150;
            if (branchPositions[i] == side::LEFT)
            {
                //Move the sprite to the left side
                branches[i].setPosition(610, height);
                //Flip the sprite round the other way
                branches[i].setRotation(180);
            }
            else if (branchPositions[i] == side::RIGHT)
            {
                //Move the sprite to the right side
                branches[i].setPosition(1330, height);
                //Set the rotation to normal
                branches[i].setRotation(0);
            }
            else
            {
                //Hide the branch
                branches[i].setPosition(3000, height);
            }
        }
        //Handle a flying log
        if (logActive)
        {
            spriteLog.setPosition(spriteLog.getPosition().x + (logSpeedX * dt.asSeconds()), spriteLog.getPosition().y + (logSpeedY * dt.asSeconds()));
            //Has the log reached the right hand edge?
            if (spriteLog.getPosition().x < -100 || spriteLog.getPosition().x > 2000)
            {
                //Set it up ready to be a whole new log next frame
                logActive = false;
                spriteLog.setPosition(810, 720);
            }
        }

        //has the player been squished by a branch?
        if (branchPositions[5] == playerSide)
        {
            //death
            paused = true;
            acceptInput = false;

            //Draw the gravestone
            spriteRIP.setPosition(525, 760);

            //hide the player
            spritePlayer.setPosition(2000,660);

            //Change the text of the message
            messageText.setString("SQUISHED!!");

            //Center it on the screen
            FloatRect textRect = messageText.getLocalBounds();

            messageText.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);

            messageText.setPosition(GAME_WIDTH / 2.0f, GAME_HEIGHT / 2.0f);

            //Play the death sound
            death.play();
        }
    }

         // End if(!paused)


        //Measure time
        Time dr = clock.restart();

        /*
        ******************************DRAW THE SCENE******************************
        */
        
        //clear everything from the last frame
        window.clear();

        //draw our game scene here
        window.draw(spriteBackground);

        //draw the clouds
        window.draw(spriteCloud1);
        window.draw(spriteCloud2);
        window.draw(spriteCloud3);
        
        //Draw the branches
        for (int i = 0; i < NUM_BRANCHES; i++)
        {
            window.draw(branches[i]);
        }

        //draw the tree
        window.draw(spriteTree);

        //Draw the player
        window.draw(spritePlayer);

        //Draw the axe
        window.draw(spriteAxe);
        
        //Draw the flying log
        window.draw(spriteLog);

        //Draw the gravestone
        window.draw(spriteRIP);

        //draw the insect
        window.draw(spriteBee);

        //Draw the score
        window.draw(scoreText);

        //Draw the timebar
        window.draw(timeBar);

        //Draw the fps
        window.draw(fps);

        //Draw the background for the score
        window.draw(Background);

        //Draw the background for the fps
        window.draw(Background2);

        if (paused)
        {
            //Draw the message
            window.draw(messageText);
        }

        // Show everything we just drew
        window.display();
    }
    return 0;
}
void updateBranches(int seed)
{
    // Move all the branches down one place
    for (int j = NUM_BRANCHES - 1; j > 0; j--)
    {
        branchPositions[j] = branchPositions[j - 1];
    }
    // Spawn a new branch at position 0
    // Left Right or none
    srand((int)time(0) + seed);
    int r = (rand() % 5);

    switch (r)
    {
        case 0:
            branchPositions[0] = side::LEFT;
            break;
        case 1:
            branchPositions[0] = side::RIGHT;
            break;
        default:
            branchPositions[0] = side::NONE;
            break;
    }
}