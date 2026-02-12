#include <bits/stdc++.h>

using namespace std;

// Observer Pattern - for future notification service
class IObserver{
    public: 
        virtual void update(string msg)=0;
        virtual ~IObserver() {}
};

// Sample observer implementation
class ConsoleNotifier : public IObserver{
    public: 
    void update(string msg){
        cout<<" [Notification] "<<msg<<endl;
    }
};

// Symbol/Mark class
class Symbol{
    private:
        char mark;
    public:
        Symbol(char m) : mark(m) {};

        char getMark() {
            return mark;
        }
};

// Board class - Dumb object that only manages the grid

class Board{
    private: 
        vector<vector<Symbol*>> grid;
        int size;
        Symbol* emptyCell;
    public:
        Board(int s) {
            size = s;
            emptyCell = new Symbol('-');
            grid = vector<vector<Symbol*>>(size, vector<Symbol*>(size, emptyCell));
        }

        bool isCellEmpty(int x,int y){
            if(x < 0 || x >= size || y < 0 || y >= size) {
                return false;
            }
            return grid[x][y] == emptyCell;
        }

        bool placeMark(int x, int y, Symbol* sym) {
            if(isCellEmpty(x,y)) {
                grid[x][y] = sym;
                return true;
            }
            return false;
        }

        Symbol* getCell(int x,int y){
            if(x < 0 || x >= size || y < 0 || y >= size) {
                return emptyCell;
            }
            return grid[x][y];
        }

        int getSize() {
            return size;
        }

        Symbol* getEmptyCell() {
            return emptyCell;
        }

        void displayBoard(){
            for(int i=0;i<size;i++){
                for(int j=0;j<size;j++){
                    cout<<grid[i][j]->getMark()<<" ";
                }
                cout<<endl;
            }
        }
};


class TicTacToePlayer{
    private:
        string name;
        Symbol* mark;
        int score;
        int playerId;
    
    public:
        TicTacToePlayer(int playerId,string name,Symbol * mark){
            this->playerId = playerId;
            this->name = name;
            this->mark = mark;
            this->score = 0;
        }

        string getName() { 
            return name;    
        }

        Symbol* getSymbol() {
            return mark;
        }

        int getScore() {
            return score;
        }

        void incrementScore() {
            score++;
        }


        ~TicTacToePlayer() {
            delete mark;
        }

};


// Stragtegy Pattern for game rules

class TicTacToeRules{
    public :
        virtual bool isValidMove(Board* board,int x,int y)=0;
        virtual bool checkWin(Board* board, Symbol* sym) =0;
        virtual bool checkDraw(Board* board) =0;
        virtual ~TicTacToeRules() {};
};

// Standard Tic Tac Toe rules
class StandardRules : public TicTacToeRules {
    public :
        bool isValidMove(Board* board,int x, int y) override {
            return board->isCellEmpty(x,y);
        }

        bool checkWin(Board* board, Symbol* sym) override {
            int size = board->getSize();

            // Row
            for(int i=0;i<size;i++){
                bool win = true;

                for(int j=0;j<size;j++){
                    if(board->getCell(i,j)->getMark() != sym->getMark()) {
                        win = false;
                        break;
                    }
                }
                if(win) return true;
            }

            // Column
            for(int i=0;i<size;i++){
                bool win = true;

                for(int j=0;j<size;j++){
                    if(board->getCell(j,i)->getMark() != sym->getMark()) {
                        win = false;
                        break;
                    }
                }
                if(win) return true;
            }

            // Diagonal
            bool win = true;

            for(int i=0;i<size;i++){
                if(board->getCell(i,i)->getMark() != sym->getMark()) {
                    win = false;
                    break;
                }
            }
            if(win) return true;    

            win = true;

            for(int i=0;i<size;i++){
                if(board->getCell(i,size-1-i)->getMark() != sym->getMark()) {
                    win = false;
                    break;
                }
            }
            return win;
        }

        bool checkDraw(Board* board) override {
            int size = board->getSize();

            for(int i=0;i<size;i++){
                for(int j=0;j<size;j++){
                    if(board->getCell(i,j) == board->getEmptyCell()){
                        return false;
                    }
                }
            }
            return true;
        }
};

// Game class --> Observable

class TicTacToeGame{
    private:
        Board* board;
        deque<TicTacToePlayer*> players;
        TicTacToeRules* rules;
        vector<IObserver*> observers;
        bool gameOver;
    
    public:
        TicTacToeGame(int size){
            board = new Board(size);
            rules = new StandardRules();
            gameOver = false;
        }

        void addPlayer(TicTacToePlayer* player){

            for(auto p : players){
                if(p->getName() == player->getName()){
                    cout<<"Player with name "<<player->getName()<<" already exists! Choose a different name."<<endl;
                    return;
                }
                if(p->getSymbol()->getMark() == player->getSymbol()->getMark()){
                    cout<<"Player with symbol "<<player->getSymbol()->getMark()<<" already exists! Choose a different symbol."<<endl;
                    return;
                }
            }
            players.push_back(player);
        }

        void addObserver(IObserver* observer){
            observers.push_back(observer);
        }

        void notifyObservers(string msg){
            for(auto obs : observers){
                obs->update(msg);
            }
        }
        
        void play(){
            if(players.size() < 2){
                cout<<"Need at least 2 players to start the game!"<<endl;
                return;
            }

            notifyObservers("Game Started!");

            while(!gameOver){

                board->displayBoard();

                // Take out the current player from dequeue
                TicTacToePlayer* currentPlayer = players.front();
                cout<<currentPlayer->getName()<<" ("<<currentPlayer->getSymbol()->getMark()<<")'s turn. Enter row and column: "<<endl;

                int x,y; 

                if(!(cin>>x>>y)){
                    cout<<"Invalid input! Please enter numeric values for row and column."<<endl;
                    cin.clear();  
                    // Clears the error state (failbit) of cin
                    // When invalid input happens, cin enters fail state
                    // and stops working. This resets it so it can work again.

                    cin.ignore(10000, '\n'); 
                    // or use : cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                    // Removes the bad input still sitting in the input buffer.
                    // It ignores up to 10000 characters or until newline is found.
                    // This prevents infinite input failure loops.

                    continue;
                }


                if(rules->isValidMove(board,x,y)){
                    board->placeMark(x,y,currentPlayer->getSymbol());
                    
                    notifyObservers(currentPlayer->getName() + " played (" + to_string(x) + "," + to_string(y) + ")");

                    if(rules->checkWin(board,currentPlayer->getSymbol())){
                        board->displayBoard();
                        
                        cout<<currentPlayer->getName()<<" wins!"<<endl;

                        currentPlayer->incrementScore();;

                        notifyObservers(currentPlayer->getName() + " wins the game!");

                        gameOver = true;
                    }
                    else if(rules->checkDraw(board)){
                        board->displayBoard();

                        cout<<"It's a draw!"<<endl;

                        notifyObservers("It's a draw!");

                        gameOver = true;
    
                    }
                    else{
                        // Move current player to the back of the queue
                        players.pop_front();
                        players.push_back(currentPlayer);
                        
                    }
                }
                else {
                    cout<<"Invalid move! Try again."<<endl;
                }
            }
        }

        ~TicTacToeGame() {
            delete board;
            delete rules;
            for(auto player : players) {
                delete player;
            }
        }
};

enum class GameType {
    STANDARD
};

class TicTacToeFactory{
    public: 
        static TicTacToeGame* createGame(GameType gt,int boardSize){
            if(GameType::STANDARD == gt){
                return new TicTacToeGame(boardSize);
            }

            return nullptr;
        }
};

// Main function to Tic Tac Toe game
int main()
{
    cout<<"Tic Tac Toe Game!"<<endl;

    cout<<"Enter board size: "<<endl;
    int boardSize ; cin>>boardSize;

    TicTacToeGame* game = TicTacToeFactory::createGame(GameType::STANDARD,boardSize);

    // add observers
    IObserver* notifier = new ConsoleNotifier();
    
    game->addObserver(notifier);

    TicTacToePlayer* player1 = new TicTacToePlayer(1,"A",new Symbol('X'));
    TicTacToePlayer* player2 = new TicTacToePlayer(2,"B", new Symbol('O'));

    game->addPlayer(player1);
    game->addPlayer(player2);

    game->play();

    delete game;
    delete notifier;
    delete player1;
    delete player2;

    return 0;

}