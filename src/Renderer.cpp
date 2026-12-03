#include "Renderer.h"
#include <algorithm>
#include <iomanip>
#include <sstream>

namespace {
constexpr SDL_Color Bg{15, 22, 29, 255}, Panel{24, 34, 43, 255},
    Grid{35, 47, 56, 255}, White{242, 245, 242, 255},
    Muted{151, 170, 180, 255}, Green{67, 170, 118, 255},
    Yellow{190, 148, 49, 255}, Gray{82, 95, 106, 255},
    Teal{47, 179, 201, 255}, Red{235, 103, 105, 255},
    Purple{168, 106, 211, 255};
constexpr int Cell = 30, Left = 24, Top = 52;
SDL_Color clueColor(LetterStatus s) {
    if (s == LetterStatus::Correct) return Green;
    if (s == LetterStatus::Present) return Yellow;
    return Gray;
}
}

void Renderer::rect(float x,float y,float w,float h,SDL_Color c) {
    SDL_SetRenderDrawColor(renderer,c.r,c.g,c.b,c.a);
    SDL_FRect r{x,y,w,h};
    SDL_RenderFillRect(renderer,&r);
}

void Renderer::text(float x,float y,const std::string& s,SDL_Color c,float scale) {
    SDL_SetRenderDrawColor(renderer,c.r,c.g,c.b,c.a);
    SDL_SetRenderScale(renderer,scale,scale);
    SDL_RenderDebugText(renderer,x/scale,y/scale,s.c_str());
    SDL_SetRenderScale(renderer,1,1);
}

void Renderer::panel(const GameSession& session, int offset) {
    rect(644,52,332,600,Panel);
    text(664,70,"WORDLE / "+std::string(session.getDifficulty()),White,2);
    const auto& snake = session.getSnake();
    std::ostringstream stats;
    stats << "SPD " << std::fixed << std::setprecision(1) << snake.getSpeed()
          << "  LEN " << snake.getBody().size();
    if (snake.getPendingGrowth()) stats << "+" << snake.getPendingGrowth();
    text(664,104,stats.str(),Muted,1.5f);
    text(664,126,"Invalid: "+std::to_string(session.getInvalidCount()),Muted,1.5f);
    text(664,157,"COLLECTED",White,1.5f);
    for (int i=0;i<WordSize;++i) {
        rect(664+i*48,176,42,42,Grid);
        if (i < static_cast<int>(session.getCollected().size()))
            text(677+i*48,189,std::string(1,session.getCollected()[i]),White,2);
    }
    const auto& history = session.getWordle().getHistory();
    text(664,236,"GUESSES: "+std::to_string(history.size())+" / unlimited",Muted,1.5f);
    constexpr int rows=7;
    int end = std::max(0,static_cast<int>(history.size())-offset);
    int begin = std::max(0,end-rows);
    for (int index=begin;index<end;++index) {
        const int y=260+(index-begin)*38;
        text(664,y+12,std::to_string(index+1),Muted);
        for (int j=0;j<WordSize;++j) {
            rect(690+j*39,y,35,34,clueColor(history[index].colors[j]));
            text(700+j*39,y+9,std::string(1,history[index].word[j]),White,2);
        }
    }
    text(664,520,"Green: correct / Yellow: present",Muted);
    text(664,536,"Gray: absent / Light: untried",Muted);
    text(664,558,session.getMessage(),session.getMessage().find("NOT")!=std::string::npos?Red:White);
    text(664,584,"@ tile: refresh letters",Teal,1.5f);
    text(664,610,"U tile: undo last letter",Purple,1.5f);
}

void Renderer::draw(const GameSession& s,int historyOffset) {
    SDL_SetRenderDrawColor(renderer,Bg.r,Bg.g,Bg.b,Bg.a);
    SDL_RenderClear(renderer);
    if (s.getState()==GameState::Menu) {
        text(340,105,"WORD SNAKE",White,4);
        text(312,168,"Think. Collect. Survive.",Teal,2);
        text(322,245,"SELECT DIFFICULTY",White,2);
        const char* names[]={"[1] EASY   +3 length","[2] MEDIUM +0.5 speed","[3] HARD   both penalties"};
        for (int i=0;i<3;++i) {
            rect(270,290+i*62,460,50,Panel);
            text(294,307+i*62,names[i],i==0?Green:(i==1?Yellow:Red),2);
        }
        text(265,505,"Arrows / WASD. Five letters: auto guess.",Muted,1.5f);
        text(265,535,"Eat cyan refresh tiles to change letters.",Muted,1.5f);
        text(265,565,"Eat purple U to undo your last letter.",Purple,1.5f);
        text(265,595,"Guess the hidden word before you crash.",Muted,1.5f);
    } else {
        text(24,18,"WORD SNAKE",White,2);
        text(322,22,"WASD / arrows   P: pause   ESC: menu",Muted);
        for (int y=0;y<GridSize;++y)
            for (int x=0;x<GridSize;++x)
                rect(Left+x*Cell,Top+y*Cell,Cell-1,Cell-1,Grid);
        for (const auto& item:s.getBoard().getItems()) {
            const Position p=item->getPosition();
            const ItemEffect effect=item->onCollect();
            const bool refresh=effect.kind==ItemKind::Refresh;
            const bool undo=effect.kind==ItemKind::Undo;
            const auto clue = s.getWordle().getLetterStatus(effect.letter);
            const SDL_Color tileColor = refresh ? Teal : undo ? Purple :
                clue ? clueColor(*clue) : Muted;
            rect(Left+p.x*Cell+2,Top+p.y*Cell+2,Cell-5,Cell-5,tileColor);
            text(Left+p.x*Cell+7,Top+p.y*Cell+7,
                std::string(1,refresh?'@':undo?'U':effect.letter),White,2);
        }
        bool head=true;
        for (Position p:s.getSnake().getBody()) {
            rect(Left+p.x*Cell+2,Top+p.y*Cell+2,Cell-5,Cell-5,head?White:Green);
            head=false;
        }
        panel(s,historyOffset);
        const auto state=s.getState();
        if (state==GameState::Won || state==GameState::Lost || state==GameState::Paused) {
            rect(104,270,440,158,Bg);
            if (state==GameState::Paused) {
                text(140,295,"PAUSED",White,3);
                text(140,360,"P: resume",Teal,2);
            } else {
                text(140,290,state==GameState::Won?"YOU WIN!":"GAME OVER",
                    state==GameState::Won?Green:Red,3);
                text(140,340,"Answer: "+s.getWordle().getAnswer(),White,2);
                text(140,385,"ESC: main menu",Muted,1.5f);
            }
        }
    }
    SDL_RenderPresent(renderer);
}
