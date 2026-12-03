#include "GameSession.h"
#include <cassert>
#include <iostream>
#include <queue>
#include <set>
#include <cstdlib>
#include <fstream>
#include <cstdio>
#include <sstream>

void testWordle() {
    using L = LetterStatus;
    auto r=WordleEngine::evaluate("APPLE","ALLEY");
    assert((r.colors==std::array<L,5>{L::Correct,L::Present,L::Absent,L::Present,L::Absent}));
    r=WordleEngine::evaluate("APPLE","PAPAL");
    assert((r.colors==std::array<L,5>{L::Present,L::Present,L::Correct,L::Absent,L::Present}));
    Dictionary d;
    WordleEngine w;
    w.start("APPLE");
    assert(!w.submit("QQQQQ",d));
    assert(w.getHistory().empty());
    for(int i=0;i<9;++i) assert(w.submit("STONE",d));
    assert(w.getHistory().size()==9 && !w.won());
    assert(w.submit("APPLE",d) && w.won());
}

void testSnake() {
    Snake s;
    assert(!s.changeDirection(Direction::Left));
    assert(s.changeDirection(Direction::Up));
    assert(!s.changeDirection(Direction::Left));
    s.grow(1);
    s.move();
    assert((s.getBody().front()==Position{5,9}));
    assert(s.getBody().size()==4);
    s.grow(3);
    assert(s.getPendingGrowth()==3);
    assert(s.changeDirection(Direction::Left)); s.move();
    assert(s.changeDirection(Direction::Down));
    assert(s.wouldHitSelf());
    // Four-cell U-shape: a departing tail is safe, unless growing.
    Snake tail;
    tail.grow(1); tail.move();
    tail.changeDirection(Direction::Up); tail.move();
    tail.changeDirection(Direction::Left); tail.move();
    tail.changeDirection(Direction::Down);
    assert(!tail.wouldHitSelf());
    assert(tail.wouldHitSelf(true));
}

void testBoard() {
    Snake s;
    Board b(42);
    b.reset(s);
    for(int round=0;round<30;++round) {
        assert(b.getItems().size()==14);
        std::set<int> positions;
        std::set<char> letters;
        int refreshes=0, undos=0;
        for(const auto& item:b.getItems()) {
            auto p=item->getPosition();
            assert(Board::inBounds(p) && !s.occupies(p));
            assert(positions.insert(p.y*GridSize+p.x).second);
            auto e=item->onCollect();
            if(e.kind==ItemKind::Letter) assert(letters.insert(e.letter).second);
            else if(e.kind==ItemKind::Refresh) ++refreshes;
            else ++undos;
        }
        assert(refreshes==1 && undos==1 && letters.size()==12);
        const auto kind=round%3==0?ItemKind::Letter:
            round%3==1?ItemKind::Refresh:ItemKind::Undo;
        Position p{-1,-1};
        for(const auto& item:b.getItems())
            if(item->onCollect().kind==kind) {p=item->getPosition(); break;}
        assert(Board::inBounds(p));
        assert(b.collect(p).has_value());
        assert(!b.collect(p).has_value());
        // Record exactly the surviving objects; refresh keeps only Undo.
        std::set<int> survivors;
        for(const auto& item:b.getItems()) {
            auto pos=item->getPosition();
            if(kind!=ItemKind::Refresh || item->onCollect().kind==ItemKind::Undo)
                survivors.insert(pos.y*GridSize+pos.x);
        }
        if(kind==ItemKind::Refresh) b.refresh(s);
        else b.replenish(s);
        assert(b.getItems().size()==14);
        for(const auto& item:b.getItems()) {
            const auto pos=item->getPosition();
            if(!survivors.count(pos.y*GridSize+pos.x))
                assert(std::abs(pos.x-p.x)>2 || std::abs(pos.y-p.y)>2);
        }
        // Inclusive boundaries of the 5x5 square, diagonals included.
        assert(b.inSpawnExclusion({p.x+2,p.y+2}));
        assert(!b.inSpawnExclusion({p.x+3,p.y}));
    }
    b.reset(s);
    assert(!b.inSpawnExclusion({0,0}));
}

void testDifficulty() {
    for(auto d:{Difficulty::Easy,Difficulty::Medium,Difficulty::Hard}) {
        Snake s;
        auto mode=makeDifficulty(d);
        mode->applyPenalty(s);
        assert(s.getSpeed()==(d==Difficulty::Easy?6.0:6.5));
        assert(s.getPendingGrowth()==(d==Difficulty::Medium?0:3));
        for(int i=0;i<3;++i) s.move();
        assert(s.getBody().size()==(d==Difficulty::Medium?3u:6u));
    }
}

// Find a safe path to an item of the desired type, avoiding other items and body.
Direction nextItemDirection(const GameSession& game, ItemKind target = ItemKind::Letter) {
    struct Node { Position pos; Direction first; };
    const Direction directions[]={Direction::Up,Direction::Down,Direction::Left,Direction::Right};
    const auto& snake=game.getSnake();
    const auto& board=game.getBoard();
    auto step=[](Position p,Direction d) {
        if(d==Direction::Up) --p.y;
        if(d==Direction::Down) ++p.y;
        if(d==Direction::Left) --p.x;
        if(d==Direction::Right) ++p.x;
        return p;
    };
    auto canVisit=[&](Position p) {
        if(!Board::inBounds(p)||snake.occupies(p)) return false;
        const Item* item=board.at(p);
        return !item||item->onCollect().kind==target;
    };
    std::queue<Node> q;
    std::set<int> seen;
    for(auto d:directions) {
        auto p=step(snake.getBody().front(),d);
        if(canVisit(p)) {
            q.push({p,d}); seen.insert(p.y*GridSize+p.x);
        }
    }
    while(!q.empty()) {
        Node n=q.front(); q.pop();
        if(board.at(n.pos)) return n.first;
        for(auto d:directions) {
            auto p=step(n.pos,d);
            if(canVisit(p)&&seen.insert(p.y*GridSize+p.x).second)
                q.push({p,n.first});
        }
    }
    assert(false && "No path to the target item");
    return Direction::Right;
}


// Move until exactly one target item is consumed.
void eatItem(GameSession& game, ItemKind kind) {
    for (int i=0;i<400;++i) {
        assert(game.getState()==GameState::Playing);
        game.steer(nextItemDirection(game,kind));
        const Item* item=game.getBoard().at(game.getSnake().nextHead());
        const bool hit=item && item->onCollect().kind==kind;
        game.tick();
        if(hit) return;
    }
    assert(false && "Timed out finding item");
}

void testSession() {
    for (auto mode : {Difficulty::Easy,Difficulty::Medium,Difficulty::Hard}) {
        GameSession game(28);
        game.start(mode);
        game.togglePause();
        auto head=game.getSnake().getBody().front();
        game.tick();
        assert(game.getSnake().getBody().front()==head);
        game.togglePause();
        for(int i=0;i<4;++i) eatItem(game,ItemKind::Letter);
        assert(game.getCollected().size()==4);
        assert(game.getSnake().getBody().size()==7);
        game.submit(); // A partial guess does nothing.
        assert(game.getCollected().size()==4);
        eatItem(game,ItemKind::Letter);
        // Fifth letter submits in the same tick, without any keyboard event.
        assert(game.getCollected().empty());
        assert(game.getSnake().getBody().size()==8);
        assert(game.getInvalidCount()+game.getWordle().getHistory().size()==1);
        if(game.getInvalidCount()) {
            assert(game.getSnake().getPendingGrowth()==(mode==Difficulty::Medium?0:3));
            assert(game.getSnake().getSpeed()==(mode==Difficulty::Easy?6:6.5));
        }
        const auto invalid=game.getInvalidCount();
        const auto guesses=game.getWordle().getHistory().size();
        game.submit();
        assert(game.getInvalidCount()==invalid && game.getWordle().getHistory().size()==guesses);
        game.toMenu();
        game.start(Difficulty::Easy);
        assert(game.getSnake().getBody().size()==3 && game.getSnake().getSpeed()==6);
        assert(game.getWordle().getHistory().empty());
        assert(!game.getWordle().getLetterStatus('A'));
        for(int i=0;i<40&&game.getState()!=GameState::Lost;++i) game.tick();
        assert(game.getState()==GameState::Lost);
    }
}

void testUndo() {
    GameSession game(28);
    game.start(Difficulty::Easy);
    eatItem(game,ItemKind::Undo);
    assert(game.getMessage()=="No letter to undo.");
    assert(game.getCollected().empty() && game.getSnake().getBody().size()==4);
    eatItem(game,ItemKind::Letter);
    eatItem(game,ItemKind::Letter);
    const auto original=game.getCollected();
    const auto length=game.getSnake().getBody().size();
    eatItem(game,ItemKind::Undo);
    assert(game.getCollected()==original.substr(0,1));
    assert(game.getSnake().getBody().size()==length+1);
    assert(game.getWordle().getHistory().empty() && game.getInvalidCount()==0);
    assert(game.getSnake().getSpeed()==6);
    eatItem(game,ItemKind::Refresh);
    assert(game.getSnake().getBody().size()==length+2);
    assert(game.getCollected()==original.substr(0,1));
    assert(game.getBoard().getItems().size()==14);
}


void testAutomaticValidGuess() {
    GameSession game(28);
    game.start(Difficulty::Easy);
    for(int i=0;i<4;++i) eatItem(game,ItemKind::Letter);
    for(int i=0;i<400;++i) {
        game.steer(nextItemDirection(game));
        const Item* item=game.getBoard().at(game.getSnake().nextHead());
        if(item) {
            const auto guess=game.getCollected()+item->onCollect().letter;
            // Register this specific collected word through the public extension API.
            const char* path="CoreTests_extra.tmp";
            { std::ofstream out(path); out << guess; assert(out.good()); }
            game.loadWords(path);
            std::remove(path);
            game.tick();
            assert(game.getCollected().empty());
            assert(game.getInvalidCount()==0);
            assert(game.getWordle().getHistory().size()==1);
            assert(game.getWordle().getHistory().front().word==guess);
            assert(game.getState()==(game.getWordle().won()?GameState::Won:GameState::Playing));
            return;
        }
        game.tick();
    }
    assert(false && "Timed out collecting fifth letter");
}

void testCluesAndDictionary() {
    Dictionary d;
    for(const auto* word : {"ABACK","ABBEY","ACORN","ADIEU","AUDIO","ALLEY","SOARE","ROATE","ZONAL"})
        assert(d.isValidWord(word));
    for(const auto* word : {"QQQQQ","ABC","ABCDEF","12345","AB-CD"})
        assert(!d.isValidWord(word));
    WordleEngine w;
    using L=LetterStatus;
    w.start("APPLE");
    assert(!w.getLetterStatus('L'));
    assert(w.submit("ALLEY",d));
    assert(w.getLetterStatus('L')==L::Present); // gray duplicate does not override yellow
    assert(w.getLetterStatus('Y')==L::Absent);
    assert(!w.getLetterStatus('Z'));
    assert(w.submit("AMPLE",d));
    assert(w.getLetterStatus('L')==L::Correct);
    assert(w.submit("ALLEY",d));
    assert(w.getLetterStatus('L')==L::Correct); // later yellow cannot downgrade green
    const auto before=w.getHistory().size();
    assert(!w.submit("QQQQQ",d));
    assert(w.getHistory().size()==before && !w.getLetterStatus('Q'));
    w.start("BRAIN");
    assert(!w.getLetterStatus('L') && w.getHistory().empty());
}

void testInflections() {
    Dictionary d;
    std::istringstream explicitForms(
#include "GuessInflections.inc"
    );
    std::string form;
    while (explicitForms >> form) {
        assert(form.size()==WordSize);
        assert(d.isValidWord(form));
    }
    // Plurals, third-person -s, -es, consonant+y -> -ies, and irregular plurals.
    for (const auto* word : {"BOOKS", "BIRDS", "TREES", "BLOGS", "VLOGS", "MEMES",
                            "PLAYS", "WALKS", "READS", "BOXES", "BUSES", "FIXES",
                            "TRIES", "CRIES", "FLIES", "TEETH", "GEESE", "WOMEN"}) {
        assert(d.isValidWord(word));
        WordleEngine engine;
        engine.start("APPLE");
        assert(engine.submit(word,d));
        assert(engine.getHistory().size()==1);
    }
    // A trailing S is not sufficient, and the five-letter rule still applies.
    for (const auto* word : {"ZZZZS", "QQQQS", "CATS", "DOGS", "GOES", "APPLES", "STUDIES"})
        assert(!d.isValidWord(word));
}

int main() {
    testWordle();
    testSnake();
    testBoard();
    testDifficulty();
    testSession();
    testUndo();
    testCluesAndDictionary();
    testAutomaticValidGuess();
    testInflections();
    std::cout << "All 9 core test groups passed.\n";
}
