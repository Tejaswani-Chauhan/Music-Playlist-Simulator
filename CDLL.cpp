#include<iostream>
#include<string>
#include<vector>
#include<sstream>
#include <cstdlib> 
#include <ctime>   
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include "imgui.h"
#include "imgui-SFML.h"
#include<optional>
#include <windows.h>
#include <cmath>
#pragma comment(lib, "winmm.lib")

using namespace std;

struct node {
    string songTitle;
    sf::Texture coverArt; 
    bool hasArt;          
    node *prev;
    node *next;
};

class CDLL {
    private:
        node *start;
        node *currentSong;
        sf::Music music;
        bool userPaused = true;
    public:
        CDLL();
        void insertAtBegin(string);
        void insertAtEnd(string);
        node* searchNode(string);
        void insertAfter(node *,string);
        void nextSong();
        void prevSong();
        void pauseSong();
        void resumeSong();
        void play();
        void shuffle();
        void toggleLoop();
        bool isLooping();
        void checkAutoPlay();
        void setVolume(float vol);
        sf::Time getTotalDuration();
        sf::Time getElapsedTime();
        void seek(sf::Time);
        string getCurrentSongTitle();
        string getNextSongTitle();
        string getPrevSongTitle();
        sf::Texture* getCurrentTexture();
        sf::Texture* getPrevTexture();
        sf::Texture* getNextTexture();
        bool isPlaying();
        void deleteFirstNode();
        void deleteLastNode();
        void deleteNode(string);
        void displayCurrentNodes();
        ~CDLL();
};

CDLL::CDLL() {
    start = nullptr;
    currentSong = nullptr;
}

string getImagePath(string title) {
    size_t dotPos = title.find_last_of('.');
    string baseName = (dotPos == string::npos) ? title : title.substr(0, dotPos);
    return "Images/" + baseName + ".jpg";
}

void CDLL::insertAtBegin(string title) {
    node *temp = new node;
    temp->songTitle = title;
    temp->hasArt = temp->coverArt.loadFromFile(getImagePath(title));
    if(start) {
        temp->next = start;
        temp->prev = start->prev;
        start->prev->next = temp;
        start->prev = temp;
        start = temp;
    } else {
        temp->next = temp;
        temp->prev = temp;
        start = temp;
    }
}

void CDLL::insertAtEnd(string title) {
    node *temp = new node;
    temp->songTitle = title;
    temp->hasArt = temp->coverArt.loadFromFile(getImagePath(title));
    if(start) {
        temp->prev = start->prev;
        temp->next = start;
        start->prev->next = temp;
        start->prev = temp;
    } else {
        temp->next = temp;
        temp->prev = temp;
        start = temp;
    }
    if(currentSong == nullptr)
        currentSong = temp;
}

node* CDLL::searchNode(string title) {
    if(start) {
        node *t = start;
        do {
            if(t->songTitle == title)
                return t;
            t = t->next;
        } while(t != start);
    }
    return nullptr;
}

void CDLL::insertAfter(node *n, string title) {
    if(n) {
        node *temp = new node;
        temp->songTitle = title;
        temp->prev = n;
        temp->next = n->next;
        n->next->prev = temp;
        n->next = temp;
    }
}

void CDLL::nextSong() {
    if(currentSong != nullptr) {
        currentSong = currentSong->next;
        play();
    }
}

void CDLL::prevSong() {
    if(currentSong != nullptr) {
        currentSong = currentSong->prev;
        play();
    }
}

void CDLL::play() {
    if(currentSong) {
        string fullPath = "Songs/" + currentSong->songTitle;
        if (!music.openFromFile(fullPath)) return;
        music.play();
        userPaused = false; 
    }
}

void CDLL::shuffle() {
    if (start == nullptr || start->next == start) return; 

    int n = 0;
    node* temp = start;
    do {
        n++;
        temp = temp->next;
    } while(temp != start);

    srand(time(0));

    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1); 
        node* nodeI = start;
        for (int k = 0; k < i; k++) nodeI = nodeI->next;
        node* nodeJ = start;
        for (int k = 0; k < j; k++) nodeJ = nodeJ->next;

        string tempTitle = nodeI->songTitle;
        sf::Texture tempArt = nodeI->coverArt;
        bool tempHasArt = nodeI->hasArt;

        nodeI->songTitle = nodeJ->songTitle;
        nodeI->coverArt = nodeJ->coverArt;
        nodeI->hasArt = nodeJ->hasArt;

        nodeJ->songTitle = tempTitle;
        nodeJ->coverArt = tempArt;
        nodeJ->hasArt = tempHasArt;
    }
}

void CDLL::toggleLoop() {
    music.setLooping(!music.isLooping());
}

bool CDLL::isLooping() {
    return music.isLooping();
}

void CDLL::checkAutoPlay() {
    if (music.getStatus() == sf::SoundSource::Status::Stopped && !userPaused) {
        nextSong();
    }
}

void CDLL::setVolume(float vol) {
    music.setVolume(vol);
}

sf::Time CDLL::getTotalDuration() { 
    return currentSong ? music.getDuration() : sf::Time::Zero; 
}

sf::Time CDLL::getElapsedTime() { 
    return currentSong ? music.getPlayingOffset() : sf::Time::Zero; 
}

void CDLL::seek(sf::Time time) { 
    if(currentSong) music.setPlayingOffset(time); 
}

string CDLL::getCurrentSongTitle() {
    if (currentSong != nullptr)
        return currentSong->songTitle;
    return "No song playing";
}

string CDLL::getNextSongTitle() {
    if (currentSong && currentSong->next) return currentSong->next->songTitle;
    return "";
}

string CDLL::getPrevSongTitle() {
    if (currentSong && currentSong->prev) return currentSong->prev->songTitle;
    return "";
}

sf::Texture* CDLL::getCurrentTexture() {
    return (currentSong && currentSong->hasArt) ? &currentSong->coverArt : nullptr;
}

sf::Texture* CDLL::getPrevTexture() {
    return (currentSong && currentSong->prev && currentSong->prev->hasArt) ? &currentSong->prev->coverArt : nullptr;
}

sf::Texture* CDLL::getNextTexture() {
    return (currentSong && currentSong->next && currentSong->next->hasArt) ? &currentSong->next->coverArt : nullptr;
}

bool CDLL::isPlaying() {
    return music.getStatus() == sf::SoundSource::Status::Playing;
}

void CDLL::pauseSong() {
    if(currentSong) { 
        music.pause(); 
        userPaused = true; 
    }
}

void CDLL::resumeSong() {
    if(currentSong) {
        if (music.getStatus() == sf::SoundSource::Status::Paused) {
            music.play();
        } else {
            play(); 
        }
        userPaused = false; 
    }
}

void CDLL::deleteFirstNode() {
    if(start) {
        if(start->prev != start) {
            if(start == currentSong)
                currentSong = start->next;
            node *t = start->next;
            start->prev->next = start->next;
            start->next->prev = start->prev;
            delete start;
            start = t;
        } else {
            if(start == currentSong)
                currentSong = nullptr;
            delete start;
            start = nullptr;
        }
    }
}

void CDLL::deleteLastNode() {
    if(start) {
        if(start->next != start) {
            if(start == currentSong)
                currentSong = start->next;
            node *t = start->prev;
            t->prev->next = start;
            start->prev = t->prev;
            delete t;
        } else {
            if(start == currentSong)
                currentSong = nullptr;
            delete start;
            start = nullptr;
        }
    }
}

void CDLL::deleteNode(string title) {
    node *n = searchNode(title);
    if(n) {
        if(n->next == n)
            currentSong = nullptr;
        if(n == currentSong)
            currentSong = currentSong->next;
        if(n == start)
            deleteFirstNode();
        else {
            n->prev->next = n->next;
            n->next->prev = n->prev;
            delete n;
        }
    }
}

void CDLL::displayCurrentNodes() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    const int COLOR_NODE = 9;   
    const int COLOR_ARROW = 10; 
    const int COLOR_TEXT = 15;  
    const int COLOR_ERROR = 12; 
    const int COLOR_RESET = 7;  

    auto setColor = [&](int color) {
        SetConsoleTextAttribute(hConsole, color);
    };

    if (currentSong == nullptr) {
        setColor(COLOR_ERROR);
        cout << "\n[!] Playlist is empty. Add songs to visualize.\n" << endl;
        setColor(COLOR_RESET);
        return;
    }

    node* nextNode = currentSong->next;
    auto formatTitle = [](string s) {
        int width = 20;
        if (s.length() > width) return s.substr(0, width - 3) + "...";
        int padLeft = (width - s.length()) / 2;
        int padRight = width - s.length() - padLeft;
        return string(padLeft, ' ') + s + string(padRight, ' ');
    };

    string s1 = formatTitle(currentSong->songTitle);
    string s2 = formatTitle(nextNode->songTitle);

    bool isWrapAround = (currentSong->next == start);

    cout << "\n";
    setColor(COLOR_NODE);
    cout << "   .------------------------.          .------------------------.\n";
    cout << "   | [";
    setColor(COLOR_TEXT); cout << s1; setColor(COLOR_NODE);
    cout << "] |          | [";
    setColor(COLOR_TEXT); cout << s2; setColor(COLOR_NODE);
    cout << "] |\n";
    cout << "   |                        |          |                        |\n";

    if (isWrapAround) {
        setColor(COLOR_ARROW); cout << ".--"; 
        setColor(COLOR_NODE);  cout << "|  (P)              (N)  |";
        setColor(COLOR_ARROW); cout << "--------->";
        setColor(COLOR_NODE);  cout << "|  (P)              (N)  |";
        setColor(COLOR_ARROW); cout << "--.\n";
        cout << "|  ";
        setColor(COLOR_NODE);  cout << "|                        |";
        setColor(COLOR_ARROW); cout << "<---------";
        setColor(COLOR_NODE);  cout << "|                        |";
        setColor(COLOR_ARROW); cout << "  |\n";
        cout << "|  ";
        setColor(COLOR_NODE);  cout << "'------------------------'          '------------------------'";
        setColor(COLOR_ARROW); cout << "  |\n";
        cout << "|                                                                  |\n";
        cout << "'------------------------------------------------------------------'\n\n";
    } else {
        cout << "   |  (P)              (N)  |";
        setColor(COLOR_ARROW); cout << "--------->";
        setColor(COLOR_NODE);  cout << "|  (P)              (N)  |\n";
        cout << "   |                        |";
        setColor(COLOR_ARROW); cout << "<---------";
        setColor(COLOR_NODE);  cout << "|                        |\n";
        cout << "   '------------------------'          '------------------------'\n\n";
    }
    setColor(COLOR_RESET); 
}

CDLL::~CDLL() {
    while(start)
        deleteFirstNode();
}

void SetupModernTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 8.0f;
    style.FrameRounding = 6.0f;
    style.GrabRounding = 6.0f;
    style.WindowBorderSize = 0.0f;
    
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg]       = ImVec4(0.05f, 0.05f, 0.07f, 0.65f);
    colors[ImGuiCol_FrameBg]        = ImVec4(0.16f, 0.16f, 0.19f, 1.00f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.20f, 0.20f, 0.24f, 1.00f);
    colors[ImGuiCol_FrameBgActive]  = ImVec4(0.28f, 0.28f, 0.32f, 1.00f);
    colors[ImGuiCol_TitleBg]        = ImVec4(0.09f, 0.09f, 0.11f, 1.00f);
    colors[ImGuiCol_TitleBgActive]  = ImVec4(0.09f, 0.09f, 0.11f, 1.00f);
    colors[ImGuiCol_Button]         = ImVec4(0.16f, 0.16f, 0.19f, 1.00f);
    colors[ImGuiCol_ButtonHovered]  = ImVec4(0.24f, 0.24f, 0.28f, 1.00f);
    colors[ImGuiCol_ButtonActive]   = ImVec4(0.35f, 0.35f, 0.40f, 1.00f);
    colors[ImGuiCol_Text]           = ImVec4(0.90f, 0.90f, 0.95f, 1.00f);
    colors[ImGuiCol_SliderGrab]     = ImVec4(0.40f, 0.70f, 0.40f, 1.00f);
    colors[ImGuiCol_SliderGrabActive]= ImVec4(0.50f, 0.80f, 0.50f, 1.00f);
}

string formatTime(sf::Time time) {
    int totalSeconds = static_cast<int>(time.asSeconds());
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    stringstream ss;
    ss << (minutes < 10 ? "0" : "") << minutes << ":" << (seconds < 10 ? "0" : "") << seconds;
    return ss.str();
}

class RoundedRectangleShape : public sf::Shape {
private:
    sf::Vector2f mySize;
    float myRadius;
    unsigned int myCornerPointCount;
public:
    RoundedRectangleShape(const sf::Vector2f& size = sf::Vector2f(0, 0), float radius = 0, unsigned int cornerPointCount = 15) {
        mySize = size;
        myRadius = radius;
        myCornerPointCount = cornerPointCount;
        update();
    }
    void setSize(const sf::Vector2f& size) { mySize = size; update(); }
    void setCornersRadius(float radius) { myRadius = radius; update(); }
    virtual std::size_t getPointCount() const { return myCornerPointCount * 4; }
    virtual sf::Vector2f getPoint(std::size_t index) const {
        float deltaAngle = 90.0f / (myCornerPointCount - 1);
        sf::Vector2f center;
        unsigned int centerIndex = index / myCornerPointCount;
        unsigned int pointIndex = index % myCornerPointCount;
        float angle = centerIndex * 90.0f + pointIndex * deltaAngle;
        float rad = angle * 3.141592654f / 180.0f;
        float x = myRadius * cos(rad);
        float y = myRadius * sin(rad);
        switch(centerIndex) {
            case 0: center.x = mySize.x - myRadius; center.y = mySize.y - myRadius; break;
            case 1: center.x = myRadius; center.y = mySize.y - myRadius; break;
            case 2: center.x = myRadius; center.y = myRadius; break;
            case 3: center.x = mySize.x - myRadius; center.y = myRadius; break;
        }
        return sf::Vector2f(center.x + x, center.y + y);
    }
};

int main() {
    int choice = 0;
    cout << "\n=== CDLL Media Player ===" << endl;
    cout << "1. Hindi Songs" << endl;
    cout << "2. English Songs" << endl;
    cout << "3. Punjabi Songs" << endl;
    cout << "4. All Songs" << endl;
    cout << "Select your playlist (1-4): ";
    cin >> choice;

    CDLL myPlaylist;
    vector<string> hindiSongs = { "Agar Tum Saath Ho.mp3", "ISHQ.mp3", "Kabira.mp3", "Kar Gayi Chull.mp3", "Maand.mp3", "Mehrama.mp3", "subhanallah.mp3", "Tera Hone Laga Hoon.mp3", "The Breakup Song.mp3", "tum se hi.mp3", "Tumhi Ho Bandhu.mp3" };
    vector<string> englishSongs = { "cheap_thrills.mp3", "dancing.mp3", "despacito.mp3", "feel_this_way.mp3", "ignite.mp3", "in_the_end.mp3", "on my way.mp3", "revolution.mp3", "there's_nothing_holding_me_back.mp3", "Water.mp3" };
    vector<string> punjabiSongs = { "Azul.mp3", "afsos.mp3", "Dooron Dooron.mp3", "Hass Hass.mp3", "Thodi Si Daaru.mp3", "Jhol.mp3" };

    if (choice == 1 || choice == 4) for(const auto& song : hindiSongs) myPlaylist.insertAtEnd(song);
    if (choice == 2 || choice == 4) for(const auto& song : englishSongs) myPlaylist.insertAtEnd(song);
    if (choice == 3 || choice == 4) for(const auto& song : punjabiSongs) myPlaylist.insertAtEnd(song);

    sf::Texture bgTexture;
    bool bgLoaded = bgTexture.loadFromFile("background.jpg");
    sf::Sprite bgSprite(bgTexture);
    if (bgLoaded) bgSprite.setScale({800.0f / bgTexture.getSize().x, 600.0f / bgTexture.getSize().y}); 

    sf::Font font;
    if (!font.openFromFile("font.TTF")) cout << "[!] Could not load font.TTF!" << endl;

    sf::Clock deltaClock;
    float volume = 50.0f; 
    myPlaylist.setVolume(volume);
    myPlaylist.play();

    sf::Vector2f leftPos{220.0f, 250.0f};   
    sf::Vector2f centerPos{400.0f, 250.0f}; 
    sf::Vector2f rightPos{580.0f, 250.0f};  
    sf::Vector2f centerSize{260.0f, 260.0f}; 
    sf::Vector2f sideSize{200.0f, 200.0f};   

    bool isShuffled = false;
    sf::Vector2f barPos{400.0f, 450.0f}; 
    float barWidth = 400.0f;
    const int numBars = 60;
    std::vector<float> waveformHeights(numBars);
    for (int i = 0; i < numBars; i++) {
        waveformHeights[i] = 5.0f + (rand() % 20) + (sin(i * 0.2f) * 10.0f);
    }
    
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Music Player");
    if (!ImGui::SFML::Init(window)) return -1;
    SetupModernTheme();

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Right) myPlaylist.nextSong();
                else if (keyPressed->code == sf::Keyboard::Key::Left) myPlaylist.prevSong();
                else if (keyPressed->code == sf::Keyboard::Key::Space) {
                    if (myPlaylist.isPlaying()) myPlaylist.pauseSong(); else myPlaylist.resumeSong();
                }
                else if (keyPressed->code == sf::Keyboard::Key::L) myPlaylist.toggleLoop();
                else if (keyPressed->code == sf::Keyboard::Key::Up) {
                    volume = min(100.0f, volume + 5.0f);
                    myPlaylist.setVolume(volume);
                }
                else if (keyPressed->code == sf::Keyboard::Key::Down) {
                    volume = max(0.0f, volume - 5.0f);
                    myPlaylist.setVolume(volume);
                }
                else if (keyPressed->code == sf::Keyboard::Key::S) {
                    isShuffled = !isShuffled;
                    if (isShuffled) {
                        myPlaylist.shuffle();
                        myPlaylist.play();
                    } else {
                        myPlaylist.play();
                    }
                }
            }
        }

        myPlaylist.checkAutoPlay();
        ImGui::SFML::Update(window, deltaClock.restart());

        window.clear(sf::Color(15, 15, 15)); 
        if (bgLoaded) window.draw(bgSprite); 

        sf::Time totalTime = myPlaylist.getTotalDuration();
        sf::Time currentTime = myPlaylist.getElapsedTime();
        float progressFactor = (totalTime.asSeconds() > 0) ? currentTime.asSeconds() / totalTime.asSeconds() : 0.0f;

        float spacing = 3.0f;
        float individualBarWidth = (barWidth / numBars) - spacing;

        for (int i = 0; i < numBars; i++) {
            float barProgress = static_cast<float>(i) / numBars;
            sf::Color barColor = (progressFactor >= barProgress) ? sf::Color::White : sf::Color(255, 255, 255, 60);
            float pulse = 0.0f;
            if (myPlaylist.isPlaying() && std::abs(progressFactor - barProgress) < 0.05f) {
                pulse = static_cast<float>(rand() % 8); 
            }
            float finalHeight = waveformHeights[i] + pulse;
            sf::RectangleShape bar({individualBarWidth, finalHeight});
            bar.setOrigin({individualBarWidth / 2.0f, finalHeight / 2.0f});
            float xPos = (barPos.x - barWidth / 2.0f) + (i * (individualBarWidth + spacing));
            bar.setPosition({xPos, barPos.y});
            bar.setFillColor(barColor);
            window.draw(bar);
        }

        if (totalTime.asSeconds() > 0) {
            sf::CircleShape knob(4.0f);
            knob.setOrigin({4.0f, 4.0f});
            knob.setPosition({(barPos.x - barWidth / 2.0f) + (barWidth * progressFactor), barPos.y});
            knob.setFillColor(sf::Color::White);
            window.draw(knob);
        }

        sf::Text timeElapsed(font, formatTime(currentTime), 12);
        timeElapsed.setPosition({barPos.x - barWidth / 2.0f, barPos.y + 10.0f});
        window.draw(timeElapsed);

        sf::Time remainingTime = totalTime - currentTime;
        sf::Text timeRemaining(font, "-" + formatTime(remainingTime), 12);
        sf::FloatRect remBounds = timeRemaining.getLocalBounds();
        timeRemaining.setPosition({barPos.x + barWidth / 2.0f - remBounds.size.x, barPos.y + 10.0f});
        window.draw(timeRemaining);

        auto createNode = [&](sf::Vector2f pos, sf::Vector2f size, sf::Color tint, sf::Texture* tex) {
            RoundedRectangleShape rect(size, 12.0f);
            rect.setOrigin({size.x / 2.0f, size.y / 2.0f}); 
            rect.setPosition(pos);
            if (tex) { rect.setTexture(tex); rect.setFillColor(tint); } 
            else { rect.setFillColor(tint); }
            rect.setOutlineThickness(1.5f);
            rect.setOutlineColor(sf::Color(255, 255, 255, 100));
            return rect;
        };

        sf::Color sideTint(100, 100, 100, 255); 
        sf::Color centerTint(255, 255, 255, 255);

        window.draw(createNode(leftPos, sideSize, sideTint, myPlaylist.getPrevTexture())); 
        window.draw(createNode(rightPos, sideSize, sideTint, myPlaylist.getNextTexture()));
        window.draw(createNode(centerPos, centerSize, centerTint, myPlaylist.getCurrentTexture()));

        string loopStr = myPlaylist.isLooping() ? "Loop: ON (L)" : "Loop: OFF (L)";
        sf::Text loopText(font, loopStr, 14);
        loopText.setFillColor(myPlaylist.isLooping() ? sf::Color::Green : sf::Color(150, 150, 150));
        loopText.setPosition({20.0f, 560.0f});
        window.draw(loopText);

        auto drawLabel = [&](string text, sf::Vector2f pos) {
            sf::Text label(font, text, 12);
            label.setFillColor(sf::Color(220, 220, 220, 255)); 
            sf::FloatRect bounds = label.getLocalBounds();
            label.setOrigin({bounds.size.x / 2.0f, bounds.position.y});
            label.setPosition(pos);
            window.draw(label);
        };

        drawLabel("[Left Arrow] Prev", {leftPos.x, leftPos.y + sideSize.y/2 + 15});
        drawLabel("[Space] Play/Pause", {centerPos.x, centerPos.y + centerSize.y/2 + 15});
        drawLabel("[Right Arrow] Next", {rightPos.x, rightPos.y + sideSize.y/2 + 15});
        drawLabel("[Up/Down] Vol", {735.0f, 540.0f});
        drawLabel("Press 'S' to Toggle Shuffle", {400.0f, 580.0f});

        string volStr = "Volume: " + to_string(static_cast<int>(volume)) + "%";
        sf::Text volText(font, volStr, 14);
        volText.setPosition({700.0f, 560.0f});
        window.draw(volText);

        string shuffleStr = isShuffled ? "Shuffled: YES (S)" : "Shuffled: NO (S)";
        sf::Text shuffleText(font, shuffleStr, 14);
        shuffleText.setFillColor(isShuffled ? sf::Color::Green : sf::Color(150, 150, 150));
        shuffleText.setPosition({20.0f, 540.0f}); 
        window.draw(shuffleText);

        ImGui::SFML::Render(window);     
        window.display();
    }
    ImGui::SFML::Shutdown();
    return 0;
}