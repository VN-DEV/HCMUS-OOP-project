#include <iostream>
#include <deque>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

const double v = 1.5;
const double a = 3.0;
const double k = 2.0;

const double h0 = 1.0;
const double h1 = 1.5;
const double h2 = 2.0;
const double h3 = 2.5;
const double p = 20.0;

class Soldier{
protected:
    string code;
    double attack;
    double defense;
    bool equipped;
    int strength;
public:
    Soldier(string code, double attack, double defense, bool equipped, int strength) : code(code), attack(attack), defense(defense), equipped(equipped), strength(strength) {}
    string getCode() const;
    double getAttack() const;
    double getDefense() const;
    bool isEquipped() const;
    int getStrength() const;

    virtual string typeCode() const = 0;
    virtual double attackFactor() const = 0;
    virtual double defenseFactor() const = 0;

    void applyGeneral(double generalFactor);
    bool beats(const Soldier& other) const;
    void weaken(double p);

    virtual string toString() const;

    virtual ~Soldier() = default;
};

string Soldier::getCode() const {
    return this->code;
}

double Soldier::getAttack() const {
    return this->attack;
}

double Soldier::getDefense() const {
    return this->defense;
}

bool Soldier::isEquipped() const {
    return this->equipped;
}

int Soldier::getStrength() const {
    return this->strength;
}

void Soldier::applyGeneral(double generalFactor) {
    if (equipped) {
        this->attack = this->attack * generalFactor * attackFactor();
        this->defense = this->defense * generalFactor * defenseFactor();
    } else {
        this->attack = this->attack * generalFactor;
        this->defense = this->defense * generalFactor;
    }

}

bool Soldier::beats(const Soldier& other) const {
    return (defense > other.attack) && (attack >= other.defense);
}

void Soldier::weaken(double p){
    this->attack = this->attack - p;
    this->defense = this->defense - p;
    if(this->attack < 0.0){
        this->attack = 0.0;
    }
    if (this->defense < 0.0){
        this->defense = 0.0;
    }
}

string Soldier::toString() const {
    ostringstream ss;
    ss << typeCode() << " " << this->code << " " << fixed << setprecision(2) << this->attack << " " << fixed << setprecision(2) << this->defense << " " << (this->equipped ? "YES" : "NO") << " " << this->strength;
    return ss.str();
}

class Valiant : public Soldier {
public:
    Valiant(string code, double attack, double defense, bool equipped, int strength) : Soldier(code, attack, defense, equipped, strength) {}
    string typeCode() const override;
    double attackFactor() const override;
    double defenseFactor() const override;
};

string Valiant::typeCode() const {
    return "V";
}

double Valiant::attackFactor() const {
    return 1.0;
}

double Valiant::defenseFactor() const {
    return v;
}

class Archer : public Soldier {
public:
    Archer(string code, double attack, double defense, bool equipped, int strength) : Soldier(code, attack, defense, equipped, strength) {}
    string typeCode() const override;
    double attackFactor() const override;
    double defenseFactor() const override;
};

string Archer::typeCode() const {
    return "A";
}

double Archer::attackFactor() const {
    return a;
}

double Archer::defenseFactor() const {
    return 1.0;
}

class Knight : public Soldier {
public:
    Knight(string code, double attack, double defense, bool equipped, int strength) : Soldier(code, attack, defense, equipped, strength) {}
    string typeCode() const override;
    double attackFactor() const override;
    double defenseFactor() const override;
};

string Knight::typeCode() const {
    return "K";
}

double Knight::attackFactor() const {
    return k;
}

double Knight::defenseFactor() const {
    return k;
}

class General : public Soldier {
private:
    double experience;
public:
    General(string code, double attack, double defense, bool equipped, int strength, double experience);
    double getExperience() const;
    string typeCode() const override;
    double attackFactor() const override;
    double defenseFactor() const override;
    double armyFactor() const;
    string toString() const override;
};

General::General(string code, double attack, double defense, bool equipped, int strength, double experience) : Soldier(code, attack, defense, equipped, strength), experience(experience) {}

double General::getExperience() const {
    return this->experience;
}

string General::typeCode() const {
    return "AG";
}

double General::attackFactor() const {
    return 1.0;
}

double General::defenseFactor() const {
    return 1.0;
}


double General::armyFactor() const {
    if (experience == 0.0){
        return h0;

    } else if (experience > 0.0 && experience <= 2){
        return h1;
    } else if (experience > 2 && experience <= 5){
        return h2;
    } else {
        return h3;
    }
}

string General::toString() const {
    ostringstream ss;
    ss << Soldier::toString() << " " << fixed << setprecision(2) << experience;
    return ss.str();
}

class Army {
private:
    string name;
    General* general;
    vector<Soldier*> soldiers;
public:
    Army();
    ~Army();
    void read(istream& is);
    string getName() const;
    General* getGeneral() const;
    const vector<Soldier*>& getSoldiers() const;
    int size() const;
    void print(ostream& os) const;
};

Army::Army() {
    this->general = nullptr;
}

Army::~Army() {
    delete general;
    for (Soldier* soldier : soldiers) {
        delete soldier;
    }
}

string Army::getName() const {
    return this->name;
}

General* Army::getGeneral() const {
    return this->general;
}

const vector<Soldier*>& Army::getSoldiers() const {
    return this->soldiers;
}

int Army::size() const {
    return (this->general != nullptr ? 1 : 0) + (int)this->soldiers.size();
}

void Army::read(istream& is){
    delete general;
    for (Soldier* soldier : soldiers) {
        delete soldier;
    }

    general = nullptr;
    soldiers.clear();
    string line;
    getline(is >> ws, line);
    istringstream iss(line);

    vector<string> tokens;
    string tok;
    while (iss >> tok) {
        tokens.push_back(tok);
    }

    int n = stoi(tokens.back());

    this->name = "";
    for (int i = 0; i <= (int)tokens.size() - 2; i++) {
        if (i > 0){
            this->name = this->name +  " ";
        }
        this->name = this->name + tokens[i];
    }

    string type, code, eqStr;
    double atk, def, exp;
    int str;

    is >> type >> code >> atk >> def >> eqStr >> str >> exp;
    this->general = new General(code, atk, def, (eqStr == "YES"), str, exp);
    double factor = this->general->armyFactor();
    for (int i = 0; i < n-1 ; i++){
        is >> type >> code >> atk >> def >> eqStr >> str;
        Soldier* s = nullptr;
        if (type == "V"){
            s  = new Valiant(code, atk, def, (eqStr == "YES"), str);
        } else if (type == "A"){
            s = new Archer(code, atk, def, (eqStr == "YES"), str);
        } else if (type == "K"){
            s = new Knight(code, atk, def, (eqStr == "YES"), str);
        } 

        if (s != nullptr){
            s->applyGeneral(factor);
            soldiers.push_back(s);
        }
    }
}

void Army::print(ostream& os) const {
    os << this->name << " " << this->size() << "\n";
    if (this->general != nullptr){
        os << this->general->toString() << "\n";
    }
    for (Soldier* s : this->soldiers){
        os << s->toString() << "\n";
    }

}

class Battle{
private:
    Army* first;
    Army* second;
public:
    Battle(Army* first, Army* second);
    void run(ostream& os);
};

Battle::Battle(Army* first, Army* second) : first(first), second(second) {}

void Battle::run(ostream& os){
    deque<Soldier*> qA, qB;
    for (Soldier* s : first->getSoldiers()){
        qA.push_back(s);
    }
    if (first->getGeneral() != nullptr){
        qA.push_back(first->getGeneral());
    }
    for (Soldier* s : second->getSoldiers()){
        qB.push_back(s);
    }
    if (second->getGeneral() != nullptr){
        qB.push_back(second->getGeneral());
    }

    os << "BATTLE\n";
    os << fixed << setprecision(2);
    int duel = 0;
    while (!qA.empty() && !qB.empty()){
        duel++;
        Soldier* sA = qA.front();
        Soldier* sB = qB.front();

        if (sA->beats(*sB)){
            sA->weaken(p);
            qB.pop_front();
            os << "DUEL " << duel << " " << sA->getCode() << " " << sB->getCode() << " A " <<  sA->getAttack() << " " << sA->getDefense() << "\n";
        } else if (sB->beats(*sA)){
            sB->weaken(p);
            qA.pop_front();
            os << "DUEL " << duel << " " << sA->getCode() << " " << sB->getCode() << " B " <<  sB->getAttack() << " " << sB->getDefense() << "\n";
        } else if (sA->getStrength() > sB->getStrength()){
            sA->weaken(p);
            qB.pop_front();
            os << "DUEL " << duel << " " << sA->getCode() << " " << sB->getCode() << " A " <<  sA->getAttack() << " " << sA->getDefense() << "\n";
        } else if (sB->getStrength() > sA->getStrength()){
            sB->weaken(p);
            qA.pop_front();
            os << "DUEL " << duel << " " << sA->getCode() << " " << sB->getCode() << " B " <<  sB->getAttack() << " " << sB->getDefense() << "\n";
        } else {
            qA.pop_front();
            qB.pop_front();
            os << "DUEL " << duel << " " << sA->getCode() << " " << sB->getCode() << " NONE\n";
        }
        
    }

    os << "RESULT\n";
    if (qA.empty() && qB.empty()){
        os << "DRAW\n";
    } else if (qA.empty()){
        os << second->getName() << " Win\n";
        os << qB.back()->toString() << "\n";
        for (int i = 0; i < (int)qB.size() - 1; i++){
            os << qB[i]->toString() << "\n";
        }
    } else if (qB.empty()){
        os << first->getName() << " Win\n";
        os << qA.back()->toString() << "\n";
        for (int i = 0; i < (int)qA.size() - 1; i++){
            os << qA[i]->toString() << "\n";
        }
    }
}

int main(){
    ifstream fin("input.txt");
    ofstream fout("output.txt");
    Army army1, army2;
    army1.read(fin);
    army2.read(fin);
    army1.print(fout);
    army2.print(fout);
    Battle battle(&army1, &army2);
    battle.run(fout);
    return 0;
}
