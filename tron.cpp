#include <SFML/Graphics.hpp>
#include <ctime>
#include <cstdlib>

using namespace sf;

const int W = 600;
const int H = 480;
int speed = 4;

struct Player
{
    int x, y, dir;
    Color color;

    Player(Color c)
    {
        x = rand() % W;
        y = rand() % H;
        color = c;
        dir = rand() % 4;
    }

    void tick()
    {
        if (dir == 0) y += 1;
        if (dir == 1) x -= 1;
        if (dir == 2) x += 1;
        if (dir == 3) y -= 1;

        if (x >= W) x = 0;
        if (x < 0) x = W - 1;
        if (y >= H) y = 0;
        if (y < 0) y = H - 1;
    }
};

void resetGame(Player& p1, Player& p2, bool field[][H], RenderTexture& t)
{
    p1 = Player(Color::Red);
    p2 = Player(Color::Green);
    for (int x = 0; x < W; x++)
        for (int y = 0; y < H; y++)
            field[x][y] = false;
    t.clear(Color::Black);
    t.display();
}

int main()
{
    srand(static_cast<unsigned>(time(0)));

    RenderWindow window(VideoMode({static_cast<unsigned>(W), static_cast<unsigned>(H)}), "The Tron Game!");
    window.setFramerateLimit(60);

    bool field[W][H] = {};

    Player p1(Color::Red), p2(Color::Green);

    RenderTexture t;
    if (!t.resize({static_cast<unsigned>(W), static_cast<unsigned>(H)}))
        return -1;
    t.setSmooth(true);
    t.clear(Color::Black);
    t.display();

    Sprite sprite(t.getTexture());

    Font font;
    if (!font.openFromFile("/System/Library/Fonts/Helvetica.ttc"))
        return -1;

    // dim overlay for game over screen
    RectangleShape overlay(Vector2f(W, H));
    overlay.setFillColor(Color(0, 0, 0, 160));

    // "YOU WIN!" text
    Text text(font, "YOU WIN!", 40);
    text.setFillColor(Color::White);
    FloatRect tb = text.getLocalBounds();
    text.setOrigin({tb.size.x / 2.f, tb.size.y / 2.f});
    text.setPosition({W / 2.f, H / 2.f - 50.f});

    // button
    RectangleShape button(Vector2f(180.f, 50.f));
    button.setFillColor(Color(70, 70, 70));
    button.setOutlineColor(Color::White);
    button.setOutlineThickness(2.f);
    button.setOrigin({90.f, 25.f});
    button.setPosition({W / 2.f, H / 2.f + 20.f});

    // button text
    Text buttonText(font, "Play Again", 26);
    buttonText.setFillColor(Color::White);
    FloatRect bb = buttonText.getLocalBounds();
    buttonText.setOrigin({bb.size.x / 2.f, bb.size.y / 2.f});
    buttonText.setPosition({W / 2.f, H / 2.f + 20.f});

    // press R hint
    Text hintText(font, "or press R", 18);
    hintText.setFillColor(Color(180, 180, 180));
    FloatRect hb = hintText.getLocalBounds();
    hintText.setOrigin({hb.size.x / 2.f, hb.size.y / 2.f});
    hintText.setPosition({W / 2.f, H / 2.f + 80.f});

    // shader
    Shader shader;
    bool useShader = Shader::isAvailable() &&
                     shader.loadFromFile("shader.frag", Shader::Type::Fragment);
    if (useShader)
        shader.setUniform("resolution", Glsl::Vec2(W, H));

    RenderStates states;
    if (useShader)
        states.shader = &shader;

    bool Game = true;

    while (window.isOpen())
    {
        while (auto e = window.pollEvent())
        {
            if (e->is<Event::Closed>())
                window.close();

            if (!Game)
            {
                // mouse click on button
                if (auto* mp = e->getIf<Event::MouseButtonPressed>())
                {
                    Vector2f mouse(static_cast<float>(mp->position.x),
                                   static_cast<float>(mp->position.y));
                    if (button.getGlobalBounds().contains(mouse))
                    {
                        resetGame(p1, p2, field, t);
                        Game = true;
                    }
                }

                // R key to restart
                if (auto* kp = e->getIf<Event::KeyPressed>())
                {
                    if (kp->code == Keyboard::Key::R)
                    {
                        resetGame(p1, p2, field, t);
                        Game = true;
                    }
                }
            }
        }

        if (Game)
        {
            if (Keyboard::isKeyPressed(Keyboard::Key::Left)  && p1.dir != 2) p1.dir = 1;
            if (Keyboard::isKeyPressed(Keyboard::Key::Right) && p1.dir != 1) p1.dir = 2;
            if (Keyboard::isKeyPressed(Keyboard::Key::Up)    && p1.dir != 0) p1.dir = 3;
            if (Keyboard::isKeyPressed(Keyboard::Key::Down)  && p1.dir != 3) p1.dir = 0;

            if (Keyboard::isKeyPressed(Keyboard::Key::A) && p2.dir != 2) p2.dir = 1;
            if (Keyboard::isKeyPressed(Keyboard::Key::D) && p2.dir != 1) p2.dir = 2;
            if (Keyboard::isKeyPressed(Keyboard::Key::W) && p2.dir != 0) p2.dir = 3;
            if (Keyboard::isKeyPressed(Keyboard::Key::S) && p2.dir != 3) p2.dir = 0;

            for (int i = 0; i < speed; i++)
            {
                p1.tick();
                p2.tick();

                if (field[p1.x][p1.y]) { Game = false; text.setFillColor(p2.color); }
                if (field[p2.x][p2.y]) { Game = false; text.setFillColor(p1.color); }

                field[p1.x][p1.y] = true;
                field[p2.x][p2.y] = true;

                CircleShape c(3);
                c.setPosition({static_cast<float>(p1.x), static_cast<float>(p1.y)});
                c.setFillColor(p1.color);
                t.draw(c);

                c.setPosition({static_cast<float>(p2.x), static_cast<float>(p2.y)});
                c.setFillColor(p2.color);
                t.draw(c);

                t.display();
            }

            window.clear();
            window.draw(sprite, states);
            window.display();
        }
        else
        {
            window.clear();
            window.draw(sprite, states);  // show frozen trail
            window.draw(overlay);         // dark overlay
            window.draw(text);            // "YOU WIN!"
            window.draw(button);          // button box
            window.draw(buttonText);      // "Play Again"
            window.draw(hintText);        // "or press R"
            window.display();
        }
    }

    return 0;
}