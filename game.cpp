#include<iostream>
#include<iomanip>
#include<cstdlib>
#include<ctime>
#include<string>
#include<fstream>

#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include<SFML/Window.hpp>
#include<SFML/Audio.hpp>
#include<SFML/Network.hpp>

using namespace std;
using namespace sf;

Music backgroundMusic;
Sound menuClickSound;
Sound fireballSound;
SoundBuffer menuClickBuffer;
SoundBuffer fireballBuffer;

class Pet;
class Player;
class Item;
class Inventory;
class Ability;

class Ability {
private:
	string name;
	string description;
	bool used;         // Flag to track if ability has been used
	int cooldown;      // Cooldown time in seconds (for future expansion)
	int effectValue;   // Value for damage, healing, or stat boost

public:
	Ability() {
		name = "None";
		description = "No ability";
		used = false;
		cooldown = 0;
		effectValue = 0;
    }
	Ability(string n, string desc, int effect) {
		name = n;
		description = desc;
		used = false;
		cooldown = 30;  
		effectValue = effect;
	}
	string getName() { return name; }
	string getDescription() { return description; }
	bool isUsed() { return used; }
	int getEffectValue() { return effectValue; }

	virtual bool useAbility(Pet* pet) {
		if (used) {
			cout << "This ability has already been used!" << endl;
			return false;
		}
		used = true;
		cout << "Using " << name  << endl;
		return true;
	}
};
class Pet {
protected:
	string name;
	int health;
	int attack_power;
	int speed;
	int defense;
	Ability* abilities[2];  
public:
	Pet() {
		name = "";
        health = 0, attack_power = 0, speed = 0, defense = 0;
        abilities[0] = new Ability();
		abilities[1] = nullptr;       
	}
	~Pet() {
        for (int i = 0; i < 2; i++) {
            if (abilities[i] != nullptr) {
                delete abilities[i];
                abilities[i] = nullptr;
            }
        }
	}
	string getname() { return name; }
	int gethealth() { return health; }
	void sethealth(int h) { health = h; }
	int getattackpower() { return attack_power; }
	void setattackpower(int ap) { attack_power = ap; }
	int getspeed() { return speed; }
	void setspeed(int s) { speed = s; }
	int getdefense() { return defense; }
	void setdefense(int d) { defense = d; }

	Ability* getAbility(int index) {
		if (index >= 0 && index < 2 && abilities[index] != nullptr) {
			return abilities[index];
		}
		return nullptr;
	}
	bool useAbility(int index, Pet* target = nullptr) {
		if (index >= 0 && index < 2 && abilities[index] != nullptr) {
			//if (target == nullptr) target = this;
			return abilities[index]->useAbility(target);
		}
        cout << "Empty" << endl;
    }
	virtual string playerLogoPath() {
		return "images/default.jpg"; // Updated path
	}

	virtual string enemyLogoPath() {
		return "images/default.jpg"; // Updated path
	}
    friend std::ostream& operator<<(std::ostream& out, const Pet& pet) {
        out << "Name: " << pet.name << endl;
        out << "Health: " << pet.health << endl;
        out << "Power: " << pet.attack_power << endl;
        out << "Speed: " << pet.speed << endl;
        out << "Defense: " << pet.defense << endl << endl;
        return out;
    }
    friend std::istream& operator>>(std::istream& in, Pet& pet) {
        string str;
        in >> str >> pet.name;
        in >> str >> pet.health;
        in >> str >> pet.attack_power;
        in >> str >> pet.speed;
        in >> str >> pet.defense;
        cout << "Name: " << pet.name << endl;
        cout << "Health: " << pet.health << endl;
        cout << "Power: " << pet.attack_power << endl;
        cout << "Speed: " << pet.speed << endl;
        cout << "Defense: " << pet.defense << endl;
    }
};

class FireballAttack : public Ability {
public:
	FireballAttack() : Ability("Fireball Attack", "Dragon launches a powerful fireball", 50) {}
	bool useAbility(Pet* pet) override {
		if (Ability::useAbility(pet)) {
			return true;
		}
		return false;
	}
};
class FlameHealing : public Ability {
public:
	FlameHealing() : Ability("Flame Healing", "Phoenix heals itself", 70) {}

	bool useAbility(Pet* pet) override {
		if (Ability::useAbility(pet)) {
			int healAmount = getEffectValue();
			int currentHealth = pet->gethealth();
			pet->sethealth(currentHealth + healAmount);
			return true;
		}
		return false;
	}
};
class SpeedBurst : public Ability {
public:
	SpeedBurst() : Ability("Speed Burst", "Unicorn increases its speed for some time", 15) {}

	bool useAbility(Pet* pet) override {
		if (Ability::useAbility(pet)) {
			int speedBoost = getEffectValue();
			int currentSpeed = pet->getspeed();
			pet->setspeed(currentSpeed + speedBoost);
			return true;
		}
		return false;
	}
};
class ClawStrike : public Ability {
public:
	ClawStrike() : Ability("Claw Strike", "Griffin slashes with powerful claws causing severe damage", 45) {}

	bool useAbility(Pet* pet) override {
		if (Ability::useAbility(pet)) {
			return true;
		}
		return false;
	}
};
class DragonRoar : public Ability {
public:
	DragonRoar() : Ability("Dragon Roar", "Dragon unleashes a mighty roar that reduces enemy speed to zero for 10 seconds", 0) {}

	bool useAbility(Pet* pet) override {
		if (Ability::useAbility(pet)) {
			cout << "Dragon unleashes a deafening roar!" << endl;
			//The actual effect is applied in the Arena class
			return true;
		}
		return false;
	}
};
class Rebirth : public Ability {
public:
	Rebirth() : Ability("Rebirth", "Phoenix revives itself if defeated", 0) {}
	bool useAbility(Pet* pet) override {
		if (Ability::useAbility(pet)) {
			return true;
		}
		return false;
	}
};
class MagicShield : public Ability {
public:
    MagicShield() : Ability("Magic Shield", "Unicorn creates a magical shields", 0) {}
	bool useAbility(Pet* pet) override {
		if (Ability::useAbility(pet)) {
			cout << "Unicorn creates a shimmering magical shield!" << endl;
			// Note: The actual effect is applied in the Arena class
			return true;
		}
		return false;
	}
};
class DiveBomb : public Ability {
public:
	DiveBomb() : Ability("Dive Bomb", "Griffin dives from above, stunning the enemy for 10 seconds", 0) {}
	bool useAbility(Pet* pet) override {
		if (Ability::useAbility(pet)) {
			return true;
		}
		return false;
	}
};

class Dragon : public Pet {
public:
	Dragon() {
		name = "Dragon";
		health = 150;
		attack_power = 20;
		speed = 6;
		defense = 10;
		abilities[0] = new FireballAttack();
		abilities[1] = new DragonRoar();  
	}
	string playerLogoPath() override {
		return "dragon.png"; 
	}
	string enemyLogoPath() override {
		return "evil dragon.png"; 
	}
};
class Phoenix : public Pet {
public:
	Phoenix() {
		name = "Phoenix";
		health = 120;
		attack_power = 10;
		speed = 5;
		defense = 20;
		abilities[0] = new FlameHealing();
		abilities[1] = new Rebirth();  
	}
	string playerLogoPath() override {
		return "phoenix.png"; 
	}
	string enemyLogoPath() override {
		return "evil phoenix.png"; 
	}
};
class Unicorn : public Pet {
public:
	Unicorn() {
		name = "Unicorn";
		health = 100;
		attack_power = 15;
		speed = 8;
		defense = 15;
		abilities[0] = new SpeedBurst();
		abilities[1] = new MagicShield();  
	}
	string playerLogoPath() override {
        return "unicorn.png";
	}
	string enemyLogoPath() override {
		return "evil unicorn.png"; 
	}
};
class Graffin : public Pet {
public:
	Graffin() {
		name = "Graffin";
		health = 130;
		attack_power = 17;
		speed = 6;
		defense = 15;
		abilities[0] = new ClawStrike();
		abilities[1] = new DiveBomb();  
	}
	string playerLogoPath() override {
		return "griffin.png"; 
	}
	string enemyLogoPath() override {
		return "evil griffin.png"; 
	}
};

class Item {
protected:
	string name;
	int price;
	string description;
public:
	Item(string name, string description, int price) {
		this->description = description;
		this->name = name;
		this->price = price;
	}
	string getname() { return name; }
	string getdescription() {return description; }
	int getprice() { return price; }

	virtual bool use(Pet* pet) = 0;
	virtual int gettype() = 0;
    static Item* createItem(int itemType);//why static?
};
class HealingPotion : public Item {
public:
	HealingPotion() : Item("Healing Potion", "Restores pet's health", 50) {
	}
	bool use(Pet* pet) {
		pet->sethealth(pet->gethealth() + 70);
		return true;
	}
	int gettype() { 
		return 1; 
	}
};
class ManaPotion : public Item {
public:
	ManaPotion() : Item("Mana Potion", "Increase Power", 40) {
	}
	bool use(Pet* pet) {
        pet->setattackpower(pet->getattackpower() + 70);
		return true;
	}
	int gettype() { 
		return 2; 
	}
};
class BuffItem : public Item {
public:
	BuffItem() : Item("Buff Item", "Boosts Speed", 60) {
	}
	bool use(Pet* pet) {
		pet->setspeed(pet->getspeed() + 5);
		return true;
	}
	int gettype() { 
		return 3; 
	}
};
class Shield : public Item {
public:
	Shield() : Item("Shield", "Reduces damage", 75) {
	}
	bool use(Pet* target) {
		target->setdefense(target->getdefense() + 50);
		return true;
	}
	int gettype() { 
		return 4; 
	}
};
Item* Item::createItem(int itemType) {
	switch (itemType) {
	case 1: return new HealingPotion();
		break;
	case 2: return new ManaPotion();
		break;
	case 3: return new BuffItem();
		break;
	case 4: return new Shield();
		break;
	}
}

class Inventory {
private:
	Item* items[4];
	int numberOfItems;

public:
	Inventory() {
		numberOfItems = 0;
		for (int i = 0; i < 4; i++) {
			items[i] = nullptr;
		}
	}

	~Inventory() {
		for (int i = 0; i < 4; i++) {
			delete items[i];
		}
	}

	bool addItem(Item* item) {
		if (numberOfItems >=4) {
			cout << "Inventory full!" << endl;
			return false;
		}
		else {
			items[numberOfItems++] = item;
			cout << item->getname() << " added to inventory." << endl;
			return true;
		}
	}

	bool removeItem(string itemName) {
		for (int i = 0; i < numberOfItems; i++) {
			if (items[i]->getname() == itemName) {
				delete items[i];
				for (int j = i; j < numberOfItems - 1; j++) {
					items[j] = items[j + 1];
				}
				items[--numberOfItems] = nullptr;
				cout << itemName << " removed from inventory." << endl;
				return true;
			}
		}
		return false;
	}

	Item* findItem(string itemName) {
		for (int i = 0; i < numberOfItems; i++) {
			if (items[i]->getname() == itemName) {
				return items[i];
			}
		}
		return nullptr; // nothing found
	}
	Item* getItemByIndex(int index) {
		if (index >= 0 && index < numberOfItems) {
			return items[index];
		}
		return nullptr;
	}
	int getNumberOfItems() {
		return numberOfItems;
	}

	void displayItems() {
		cout << "Inventory items:" << endl;
		if (numberOfItems == 0) {
			cout << "  Empty" << endl;
			return;
		}
		for (int i = 0; i < numberOfItems; i++) {
			cout << i + 1 << ". " << items[i]->getname() << endl;
		}
	}
};
class Player {
private:
	string name;
	int level;
	int currency;
    int score;
    int wins;
	Pet* playerPet[4];
	Pet* enemyPet[4];
	int numOfPet;
	Inventory* inventory;
    Pet* guild[4];
public:
	Player(string n) {
		name = n;
        level = 1, score = 0, wins = 0, currency = 200, numOfPet = 0;
		inventory = new Inventory();
		for (int i = 0; i < 4; i++) {
			playerPet[i] = nullptr;
			enemyPet[i] = nullptr;
		}
	}
    bool playerWins;
	string getname() { return name; }
	void setname(string n) { name = n; }
    int getNumOfPets() { return numOfPet; }
    int getCurrency() { return currency; }
    Inventory* getInventory() { return inventory; }
	
    Pet* getPet(int index) {
		if (index >= 0 && index < numOfPet) {
			return playerPet[index];
		}
		return nullptr;
	}
   void addpet(Pet* pet) {
		if (numOfPet >= 4) {
			cout << "Maximum Pet Capacity Reached" << endl;
		}
		else {
			playerPet[numOfPet] = pet;
			numOfPet++;
			cout << pet->getname() << " has been added to your pets!" << endl << endl;
		}
	}
	void displaypet() {
		cout << name << "'s Pets: " << endl;
		for (int i = 0; i < numOfPet; ++i) {
            cout << i + 1 << " " << playerPet[i]->getname() << endl;
		}
	}
	void displaydetailedPets() {
		cout << name << "'s Pets: " << endl;
		for (int i = 0; i < numOfPet; ++i) {
			cout << "- " << playerPet[i]->getname() << "( Health: " << playerPet[i]->gethealth() <<", Attack Power: " << playerPet[i]->getattackpower() << ", Defense: " << playerPet[i]->getdefense() << ", Speed: " << playerPet[i]->getspeed() << endl;
		}
	}
	void checkInventory() {
		cout << endl<<"=== Inventory ===" << endl;
		cout << "Current Currency: " << currency << endl;
		inventory->displayItems();
	}
	bool spendCurrency(int amount) {
		if (currency >= amount) {
			currency -= amount;
			cout << "Spent " << amount << " Remaining: " << currency << endl;
			return true;
		}
		cout << "Not enough currency!" << endl;
		return false;
	}
    void levelup() {
        if (playerWins) {
            score += (rand() % 40) + 10;
            if (score >= (level + 1) * 100) {
                level++;
            }
            wins++;
            currency += 50;
        }
    }
    void ShowLeaderBoard(){
        cout << endl << "================ LEADERBOARD ================" << endl;
        cout << left << setw(15) << "Name"<< setw(10) << "Score"<< setw(10) << "Level"<< setw(10) << "Wins" << endl;
        cout << left << setw(15) << name << setw(10) << score << setw(10) << level << setw(10) << wins << endl;
    }
    // Overloaded operators for file handling
    friend ostream& operator<<(ostream& out, Player& player) {
        out << "Name: " << player.name << endl;
        out << "Level: " << player.level << endl;
        out << "Currency: " << player.currency << endl;
        out << "Score: " << player.score << endl;
        out << "Wins: " << player.wins << endl;
        out << "Number of Pets: " << player.numOfPet << endl << endl;
        return out;
    }
    friend istream& operator>>(istream& in, Player& player) {
        string str;
        in >> str >> player.name;
        in >> str >> player.level;
        in >> str >> player.currency;
        in >> str >> player.score;
        in >> str >> player.wins;
        in >> str >> player.numOfPet;
        cout << "Name: " << player.name << endl;
        cout << "Level: " << player.level << endl;
        cout << "Currency: " << player.currency << endl;
        cout << "Score: " << player.score << endl;
        cout << "Wins: " << player.wins << endl;
        cout << "Number of Pets: " << player.numOfPet << endl << endl;
        return in;
    }
};
class Guild {
private:
    Player* player;
	Pet* guild[4];
	int numPets;
public:
	Guild() {
		for (int i = 0; i < 4; i++) {
			guild[i] = nullptr;
		}
		numPets = 0;
        player = nullptr;
	}
	bool addMember(Pet* pet) {
		if (numPets >= 4) {
			cout << "Guild full! Cannot add member" << endl;
			return false;
		}
		for (int i = 0; i < numPets; i++) {
			if (guild[i] == pet) {
				cout << "Pet already in the guild" << endl;
				return false;
			}
		}
			guild[numPets] = pet;
			numPets++;
			cout << "Pet " << pet->getname() << " added to Guild" << endl;
			return true;
		}
	bool removeMember(Pet* pet) {
		bool found;
		for (int i = 0; i < numPets; i++) {
			if (guild[i] == pet) {
				found = true;
			}
			if (found && i < numPets - 1) {
				guild[i] = guild[i + 1];
			}
		}
		if (found) {
			guild[numPets-1] = nullptr;
			cout << pet->getname() << " has left the guild." << endl;
			return true;
		}
		else {
			cout << pet->getname() << "Not Found in Guild" << endl;
			return false;
		}
	}
	bool assignRole(Pet* pet, string role) {
		for (int i = 0; i < numPets; i++) {
			if (guild[i] == pet) {
				cout << pet->getname() << " has been assigned the role of " << role << endl;
				return true;
			}
		}
		cout << pet->getname() << "Not Found in Guild" << endl;
		return false;
	}
	void displayMembers() {
		if (numPets == 0) {
			cout << "This guild has no members!" << endl;
			return;
		}
		else {
			cout << endl << "=== Guild Members ===" << endl;
			for (int i = 0; i < numPets; i++) {
				cout << i + 1 << ". " << guild[i]->getname()<< endl;
			}
		}
	}
    Pet* getGuildMember(int i) {
        return guild[i];
    }
};
class TrainingCamp {
public:
    void trainingPet(Pet* pet) {
        cout << "Welcome to the Training Camp"<<endl;
        cout << "Training " << pet->getname() <<endl;
        cout << "Choose attribute to train: "<<endl;
        cout << "1. Health" << endl << "2. Attack Power" << endl << "3. Speed" << endl << "4. Defense";
        int choice;
        do {
            cin >> choice;
            if (choice < 1 || choice > 4) {
                cout << "Invalid choice.\n";
                return;
            }
        } while (choice < 1 || choice > 4);

        string imagePath;
        if (pet->getname() == "Dragon") { imagePath = "dragon training.png"; }
        else if (pet->getname() == "Phoenix") { imagePath = "phoenix training.png"; }
        else if (pet->getname() == "Unicorn") { imagePath = "unicorn training.png"; }
        else if (pet->getname() == "Graffin") { imagePath = "griffin training.png"; }
        else {
            cout << "No training image found for this pet" << endl;
            return; }

        int TrainingWidth = 800, TrainingHeight = 600;
        RenderWindow window(VideoMode(TrainingWidth, TrainingHeight), "Training Camp", Style::Default);
        Texture TrainingTexture;
        Sprite TrainingSprite(TrainingTexture);
        TrainingTexture.loadFromFile(imagePath);

        float scaleX = static_cast<float>(TrainingWidth) / TrainingTexture.getSize().x;  // Fitting to screen
        float scaleY = static_cast<float>(TrainingHeight) / TrainingTexture.getSize().y;
        TrainingSprite.setScale(scaleX, scaleY);

        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed ||
                    (event.type == Event::KeyPressed && event.key.code == Keyboard::Enter)) {
                    window.close();
                }
                if (event.type == Event::Resized) {
                    window.setView(View(FloatRect(0, 0, event.size.width, event.size.height)));
                    float newScaleX = static_cast<float>(event.size.width) / TrainingTexture.getSize().x;
                    float newScaleY = static_cast<float>(event.size.height) / TrainingTexture.getSize().y;
                    TrainingSprite.setScale(newScaleX, newScaleY);
                }
            }
            window.clear();
            window.draw(TrainingSprite);
            window.display();
        }
        switch (choice) {
        case 1:
            pet->sethealth(pet->gethealth() + 10);
            cout << "Health increased to " << pet->gethealth() << endl;
            break;
        case 2:
            pet->setattackpower(pet->getattackpower() + 5);
            cout << "Attack Power increased to " << pet->getattackpower() << endl;
            break;
        case 3:
            pet->setspeed(pet->getspeed() + 2);
            cout << "Speed increased to " << pet->getspeed() << endl;
            break;
        case 4:
            pet->setdefense(pet->getdefense() + 3);
            cout << "Defense increased to " << pet->getdefense() << endl;
            break;
        }
        cout << "Training completed!"<<endl;
    }
};
class Shop {
private:
	string name;
	Item* itemType[4];
	int quantities[4];
public:
	Shop() {};
	Shop(string name) {
		this->name = name;
		itemType[0] = new HealingPotion();
		itemType[1] = new ManaPotion();
		itemType[2] = new BuffItem();
		itemType[3] = new Shield();
		for (int i = 0; i < 4; i++) {
			quantities[i] = 5;
		}
	}
	~Shop() {
		for (int i = 0; i < 4; i++) {
			delete itemType[i];
		}
	}
	void displayItems() {
		cout << endl << "=== " << name << " ===" << endl;
		for (int i = 0; i < 4; i++) {
			cout << i + 1 << ". " << itemType[i]->getname()<< " - " << itemType[i]->getdescription()<< " [ Price: " << itemType[i]->getprice()<< ", Quantity: " << quantities[i] << "]" << endl;
		}
	}
	bool buyItem(Player* player, int itemIndex) {
		int i = itemIndex - 1;
		if (i < 0 || i >= 4 || quantities[i] <= 0) {
			cout << "Item not available!" << endl;
			return false;
		}
		int price = itemType[i]->getprice();
		if (!player->spendCurrency(price)) {
			return false;
		}
		Item* newItem; 
		newItem = Item::createItem(itemType[i]->gettype());
		if (player->getInventory()->addItem(newItem)) {
			quantities[i]--;
			cout << "Purchased " << newItem->getname() << "." << endl;
			return true;
		}
		else {
			delete newItem;
			return false;
		}
	}
};
Pet* createPet(int num) {
	Pet* newPet = nullptr;
	switch (num) {
    case 1: return new Dragon();
        break;
	case 2: return new Phoenix();
        break;
	case 3: return new Unicorn();
        break;
	case 4: return new Graffin();
        break;
    default: cout << "Invalid pet type!" << endl;
		return nullptr;
	}
}

class Fireball {
public:
	CircleShape shape;
	int damage;
	bool fromPlayer;
	bool active;

	Fireball() {
		active = false;
	}

	void create(float x, float y, int dmg, bool isPlayer) {
		shape.setRadius(3);
		shape.setPosition(x, y);
		damage = dmg;
		fromPlayer = isPlayer;
		active = true; 

		if (isPlayer) {                             	// Red fireballs for player, blue for enemy
			shape.setFillColor(Color::Yellow);
		}
		else {
			shape.setFillColor(Color::Red);
		}
	}
	void update() {
		if (!active) return;
		if (fromPlayer) {
			shape.move(5, 0); // Move right
		}
		else {
			shape.move(-5, 0); // Move left
		}
	}
};
                    
bool loadBackgroundMusic() {
	backgroundMusic.openFromFile("background music.ogg");
	backgroundMusic.setLoop(true);
	backgroundMusic.setVolume(50);
	backgroundMusic.play();

}
bool loadSoundEffects() {
	bool allLoaded = true;

	// Load menu click sound
	if (!menuClickBuffer.loadFromFile("menu click.ogg")) {
		cout << "Failed to load menu click sound!" << endl;
		allLoaded = false;
	}
	else {
		menuClickSound.setBuffer(menuClickBuffer);
	}
	// Load fireball sound
	if (!fireballBuffer.loadFromFile("gunshot.ogg")) {
		cout << "Failed to load fireball sound!" << endl;
		allLoaded = false;
	}
	else {
		fireballSound.setBuffer(fireballBuffer);
	}
	return allLoaded;
}
class Arena {
private:
    // Background
    Texture backgroundTexture;    //Texture stores an image
    Sprite background;              //SPrite Draw image 
    
    // Player pet
    Texture playerPetTexture;
    Sprite playerPetSprite;
    int playerHealth;
    int playerAttack;
    int playerSpeed;
    int playerDefense;
   
    // Special ability 
    bool specialAbilityUsed;         
    Clock specialAbilityTimer;   //Clock measures time    
    bool specialEffectActive;        
    Clock specialEffectTimer;  
 
    // Enemy pet
    Texture enemyPetTexture;
    Sprite enemyPetSprite;
    int enemyHealth;
    int enemyAttack;

    // Fireballs 
    Fireball playerFireballs[50];
    Fireball enemyFireballs[50];
    Clock playerFireCool;
    Clock enemyFireCool;

    //Enemy Movement
    bool enemyMovingUp;
    Clock enemyMovementClock;
    bool enemyMovingLeft;
    Clock enemyHorizontalMovementClock;

    // Special ability text
    Text abilityText;           //text on screen
    Text abilityInstructionText;

    // Health text display
    Text playerHealthText;
    Text enemyHealthText;
    RectangleShape playerHealthBar;
    RectangleShape playerHealthBg;
    RectangleShape enemyHealthBar;
    RectangleShape enemyHealthBg;

    // Obstacles
    RectangleShape Obstacles[2];
    Texture obstacleTexture;
                    
    Font font;  //load font

    bool gameEnded;
    Inventory* playerInventory;
    Pet* playerPet;
    Player* arenaplayer;

    // Message display
    Text messageText;
    Clock messageClock;
    bool showMessage;

    //healing potion
    Texture healingPotionTexture;
    Sprite healingPotionSprite;
    bool potionActive;
    Clock potionSpawnTimer;

    //Special ability effects
    Texture fireballEffectTexture;
    Sprite fireballEffectSprite;

    bool dragonRoarActive;
    bool magicShieldActive;
    bool diveBombActive;
    bool phoenixRebirthAvailable;
    Clock abilityEffectTimer;
    bool secondAbilityUsed;

    // Random background
    Texture backgroundTextures[2];
    int currentBackground;

    // Enemy original speed (for Dragon Roar effect)
    int enemyOriginalSpeed;

public:
    Arena() {
        gameEnded = false;
        enemyMovingUp = true;
        enemyMovingLeft = true;
        playerPet = nullptr;
        playerInventory = nullptr;
        showMessage = false;
        specialAbilityUsed = false;
        specialEffectActive = false;

        dragonRoarActive = false;
        magicShieldActive = false;
        diveBombActive = false;
        phoenixRebirthAvailable = false;
        secondAbilityUsed = false;

        potionActive = false;

        enemyOriginalSpeed = 0;
    }

    void loadArena(Pet* pet, Player* player) {
        
        playerPet = pet;
        playerInventory = player->getInventory();
        arenaplayer = player;

        srand(time(nullptr));
        font.loadFromFile("candyman-nrdq1.ttf"); // Load Fnt

        // Load backgrounds
        if (!backgroundTextures[0].loadFromFile("background 2.png") || !backgroundTextures[1].loadFromFile("background 1.png")) {
            cout << "Could not load one or more background images. Using default." << endl;
            
            backgroundTextures[0].create(800, 600);
            Image defaultBg;
            defaultBg.create(800, 600, Color::White);
            backgroundTextures[0].update(defaultBg);
            backgroundTextures[1] = backgroundTextures[0];
        }
        currentBackground = rand() % 2;  // Randomly select background out of two
        backgroundTexture = backgroundTextures[currentBackground];
        background.setTexture(backgroundTexture);
        background.setScale(800.0f / backgroundTexture.getSize().x, 600.0f / backgroundTexture.getSize().y);

        // Load player pet
        playerPetTexture.loadFromFile(pet->playerLogoPath());
        playerPetSprite.setTexture(playerPetTexture);
        playerPetSprite.setScale(0.3, 0.3); //PLayer Sprite scaled down 30% in x and y
        playerPetSprite.setPosition(100, 300);

        playerHealth = pet->gethealth();
        playerAttack = pet->getattackpower();
        playerSpeed = pet->getspeed();
        playerDefense = pet->getdefense();

        // Create random enemy pet (1-4)
        int randPet = rand() % 4 + 1;
        Pet* enemy = createPet(randPet);

        enemyPetTexture.loadFromFile(enemy->enemyLogoPath());
        enemyPetSprite.setTexture(enemyPetTexture);
        enemyPetSprite.setScale(0.3, 0.3);
        enemyPetSprite.setPosition(600, 300);

        enemyHealth = enemy->gethealth();
        enemyAttack = enemy->getattackpower();
        enemyOriginalSpeed = enemy->getspeed(); // For effects like Dragon Roar

        // Load special ability effect textures
        if (!fireballEffectTexture.loadFromFile("fireball.png")) {
           // If Could not load fireball effect then use default
            fireballEffectTexture.create(50, 50);
            Image fireballImg;
            fireballImg.create(50, 50, Color(255, 165, 0));
            fireballEffectTexture.update(fireballImg);
        }
        fireballEffectSprite.setTexture(fireballEffectTexture);
        fireballEffectSprite.setScale(0.2, 0.2);
        fireballEffectSprite.setPosition(-100, -100); 

        // healing potion texture
        healingPotionTexture.loadFromFile("healing potion.png");
        healingPotionSprite.setTexture(healingPotionTexture);
        healingPotionSprite.setScale(0.15, 0.15);
        healingPotionSprite.setPosition(-100, -100); // Off-screen initially

        // Check for Phoenix's Rebirth ability
        if (pet->getname() == "Phoenix") {
            Ability* ability = pet->getAbility(1);
            if (ability && ability->getName() == "Rebirth") {
                phoenixRebirthAvailable = true;
            }
        }
        // Setup health text displays
        playerHealthText.setFont(font);
        playerHealthText.setCharacterSize(16); //text size
        playerHealthText.setFillColor(Color::White);
        playerHealthText.setPosition(10, 10);
        enemyHealthText.setFont(font);
        enemyHealthText.setCharacterSize(16);
        enemyHealthText.setFillColor(Color::White);
        enemyHealthText.setPosition(650, 10);

        // Setup health bars 
        playerHealthBg.setSize(Vector2f(50, 5));
        playerHealthBg.setFillColor(Color(100, 100, 100)); //grey background
        playerHealthBg.setPosition(10, 30);
        playerHealthBar.setSize(Vector2f(50, 5));
        playerHealthBar.setFillColor(Color::Green);
        playerHealthBar.setPosition(10, 30);

        enemyHealthBg.setSize(Vector2f(50, 5));
        enemyHealthBg.setFillColor(Color(100, 100, 100));
        enemyHealthBg.setPosition(650, 30);
        enemyHealthBar.setSize(Vector2f(50, 5));
        enemyHealthBar.setFillColor(Color::Red);
        enemyHealthBar.setPosition(650, 30);

        //obstacle texture
        obstacleTexture.loadFromFile("obstacle.png");
        Obstacles[0].setSize(Vector2f(25, 80));
        Obstacles[0].setPosition(290, 410);
        Obstacles[1].setSize(Vector2f(20, 70));
        Obstacles[1].setPosition(350, 100);
        for (int i = 0; i < 2; i++) {
            if (obstacleTexture.getSize().x > 0) {
                Obstacles[i].setTexture(&obstacleTexture);
            }
        }

        // Initialize all fireballs as inactive becasue they will be used when shot
        for (int i = 0; i < 50; i++) {
            playerFireballs[i].active = false;
            enemyFireballs[i].active = false; }

        // Setup message text
        messageText.setFont(font);
        messageText.setCharacterSize(20);
        messageText.setFillColor(Color::White);
        messageText.setPosition(300, 500);
        messageText.setString("");

        // Start timers
        playerFireCool.restart();
        enemyFireCool.restart();
        enemyMovementClock.restart();
        enemyHorizontalMovementClock.restart();
        potionSpawnTimer.restart();
        abilityEffectTimer.restart();
    }

    // Show a message on screen for a short duration
    void showItemMessage(string message) {
        messageText.setString(message);
        showMessage = true;
        messageClock.restart();
    }

    // Use an item from player's inventory on the pet
    bool useItemFromInventory(string itemName) {
        Item* item = playerInventory->findItem(itemName);
        if (item != nullptr) {
            bool itemUsed = item->use(playerPet);

            if (itemUsed) {
              
                float healthPercent = (float)playerHealth / (float)playerPet->gethealth();
                if (healthPercent > 1.0) healthPercent = 1.0; 
                playerHealthBar.setSize(Vector2f(50 * healthPercent, 5));

                showItemMessage("Used " + item->getname() );
                playerInventory->removeItem(itemName);
                return true;
            }
        }
        else {
            showItemMessage("No " + itemName + " available!");
        }
        return false;
    }

    // Use special ability
    bool useSpecialAbility() {
        if (specialAbilityUsed) {
            showItemMessage("Special ability already used!");
            return false;
        }
        
        Ability* ability = playerPet->getAbility(0);
        if (ability->useAbility(playerPet)) {
            specialAbilityUsed = true;
            specialEffectActive = true;
          /*  specialEffectTimer.restart();*/
            string abilityName = ability->getName();

            if (abilityName == "Fireball Attack") {
                for (int i = 0; i < 50; i++) {
                    if (!playerFireballs[i].active) {
                        // Create a larger, more powerful fireball
                        playerFireballs[i].create(playerPetSprite.getPosition().x + 50,playerPetSprite.getPosition().y + 25,ability->getEffectValue(), true);
                        playerFireballs[i].shape.setRadius(8); // Bigger size
                        playerFireballs[i].shape.setFillColor(Color(255, 200, 0)); // Brighter yellw color

                        // Position fireball effect sprite
                        fireballEffectSprite.setPosition(
                            playerPetSprite.getPosition().x + 70,playerPetSprite.getPosition().y - 20);
                        break;
                    }
                }
                showItemMessage("Dragon unleashes Fireball Attack");
            }
            else if (abilityName == "Flame Healing") {
                playerHealth = playerPet->gethealth();

                float healthPercent = (float)playerHealth / (float)playerPet->gethealth();  // Update Health Bar
                if (healthPercent > 1.0) healthPercent = 1.0; 
                playerHealthBar.setSize(Vector2f(50 * healthPercent, 5));
                showItemMessage("Phoenix uses Flame Healing!");
            }
            else if (abilityName == "Speed Burst") {
                playerSpeed = playerPet->getspeed();
                showItemMessage("Unicorn uses Speed Burst!");
            }
            else if (abilityName == "Claw Strike") {
                for (int i = 0; i < 50; i++) {
                    if (!playerFireballs[i].active) {
                        playerFireballs[i].create(
                        playerPetSprite.getPosition().x + 50,playerPetSprite.getPosition().y + 25,ability->getEffectValue(),true);
                        playerFireballs[i].shape.setRadius(6); // Medium size
                        playerFireballs[i].shape.setFillColor(Color(200, 200, 200)); // Silver color
                        break;
                    }
                }
                showItemMessage("Griffin unleashes Claw Strike!");
            }

            return true;
        }

        return false;
    }
    bool useSecondAbility() {
        if (secondAbilityUsed) {
            showItemMessage("Second ability already used");
            return false;
        }

        Ability* ability = playerPet->getAbility(1);

        // Use the ability and handle the effect
        if (ability->useAbility(playerPet)) {
            secondAbilityUsed = true;
            string abilityName = ability->getName();

            if (abilityName == "Dragon Roar") {
                dragonRoarActive = true;
                abilityEffectTimer.restart();
                showItemMessage("Dragon Roar activated!");
            }
            else if (abilityName == "Magic Shield") {
                magicShieldActive = true;
                abilityEffectTimer.restart();
                showItemMessage("Magic Shield activated!");
            }
            else if (abilityName == "Dive Bomb") {
                diveBombActive = true;
                abilityEffectTimer.restart();
                showItemMessage("Dive Bomb stuns enemy!");
            }
            else if (abilityName == "Rebirth") {
                phoenixRebirthAvailable = true;
                showItemMessage("Phoenix Rebirth ready if needed!");
            }

            return true;
        }

        return false;
    }

    // Method to spawn healing potion
    void spawnHealingPotion() {
        if (!potionActive && potionSpawnTimer.getElapsedTime().asSeconds() > 25.0f) {
            potionActive = true;
            healingPotionSprite.setPosition(200, 300);
            potionSpawnTimer.restart();
        }
    }
    bool collectHealingPotion() {
        // playersprite getGlobalBounds returns a rectangle that changes with sprite
        if (potionActive && playerPetSprite.getGlobalBounds().intersects(healingPotionSprite.getGlobalBounds())) {
            potionActive = false;
            healingPotionSprite.setPosition(-100, -100); 

            Item* newPotion = new HealingPotion();

            if (playerInventory->addItem(newPotion)) {              // Add to player's inventory
                showItemMessage("Healing Potion added to inventory!");
                return true;
            }
            else {
                delete newPotion;
                showItemMessage("Inventory full! Couldn't add potion.");
                return false;
            }
        }
        return false;
    }

    void run() {
        RenderWindow window(VideoMode(800, 600), "Pet Battle Arena");
        
        Text gameOverText;
        gameOverText.setFont(font);
        gameOverText.setCharacterSize(100);
        gameOverText.setPosition(250, 250);

        // Main game loop
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed)
                    window.close();

                if (gameEnded && event.type == Event::KeyPressed && event.key.code == Keyboard::Return)
                    window.close();

                // Item and ability usage with direct key presses
                if (!gameEnded && event.type == Event::KeyPressed) {
                    if (event.key.code == Keyboard::Q) {
                        useItemFromInventory("Healing Potion");
                    }
                    else if (event.key.code == Keyboard::W) {
                        useItemFromInventory("Buff Item");
                    }
                    else if (event.key.code == Keyboard::E) {
                        useItemFromInventory("Shield");
                    }
                    else if (event.key.code == Keyboard::R) {
                        useItemFromInventory("Mana Potion");
                    }
                    else if (event.key.code == Keyboard::F) {
                        if (useSpecialAbility()) {
                            Ability* ability = playerPet->getAbility(0);
                        }
                    }
                    else if (event.key.code == Keyboard::G) {
                        useSecondAbility();
                    }
                }
            }
            if (!gameEnded) {
                spawnHealingPotion();
                collectHealingPotion();

                float elapsedTime = abilityEffectTimer.getElapsedTime().asSeconds(); //update ability effect

                if (elapsedTime > 4.0) {
                    if (dragonRoarActive) {
                        dragonRoarActive = false;
                    }
                    if (magicShieldActive) {
                        magicShieldActive = false;
                    }
                    if (diveBombActive) {
                        diveBombActive = false;
                    }
                }
                // Player movement with arrow keys
                if (Keyboard::isKeyPressed(Keyboard::Up))
                    playerPetSprite.move(0, -3 * playerSpeed / 10.0); 
                if (Keyboard::isKeyPressed(Keyboard::Down))
                    playerPetSprite.move(0, 3 * playerSpeed / 10.0);
                if (Keyboard::isKeyPressed(Keyboard::Left))
                    playerPetSprite.move(-3 * playerSpeed / 10.0, 0);
                if (Keyboard::isKeyPressed(Keyboard::Right))
                    playerPetSprite.move(3 * playerSpeed / 10.0, 0);

                //Collision with obstacles
                bool collidesWithObstacle = false;         
                FloatRect playerBounds = playerPetSprite.getGlobalBounds();
                for (int i = 0; i < 2; i++) {
                    if (playerBounds.intersects(Obstacles[i].getGlobalBounds())) {
                        collidesWithObstacle = true;
                        break;
                    }
                }
                if (collidesWithObstacle) {  //opposite movement if collided
                    if (Keyboard::isKeyPressed(Keyboard::Up))
                        playerPetSprite.move(0, 3 * playerSpeed / 10.0); 
                    if (Keyboard::isKeyPressed(Keyboard::Down))
                        playerPetSprite.move(0, -3 * playerSpeed / 10.0); 
                    if (Keyboard::isKeyPressed(Keyboard::Left))
                        playerPetSprite.move(3 * playerSpeed / 10.0, 0); 
                    if (Keyboard::isKeyPressed(Keyboard::Right))
                        playerPetSprite.move(-3 * playerSpeed / 10.0, 0); 
                }
                //Keep player within Screen
                if (playerPetSprite.getPosition().y < 0)
                    playerPetSprite.setPosition(playerPetSprite.getPosition().x, 0);
                if (playerPetSprite.getPosition().y > 550)
                    playerPetSprite.setPosition(playerPetSprite.getPosition().x, 550);
                if (playerPetSprite.getPosition().x < 0)
                    playerPetSprite.setPosition(0, playerPetSprite.getPosition().y);
                if (playerPetSprite.getPosition().x > 750) 
                    playerPetSprite.setPosition(750, playerPetSprite.getPosition().y);

              
                if (specialEffectActive && specialEffectTimer.getElapsedTime().asSeconds() > 3.0) {
                    specialEffectActive = false;
                }

                if (Keyboard::isKeyPressed(Keyboard::Space) && playerFireCool.getElapsedTime().asMilliseconds() > 300) {
                    for (int i = 0; i < 50; i++) {
                        if (!playerFireballs[i].active) {
                            playerFireballs[i].create(playerPetSprite.getPosition().x + 50,playerPetSprite.getPosition().y + 25,playerAttack, true);
                            fireballSound.play();  // Play fireball sound
                            playerFireCool.restart();   //fire cooldown
                            break;
                        }
                    }
                }
                // Enemy movement 
                if (!diveBombActive || !dragonRoarActive) {
                    if (enemyMovementClock.getElapsedTime().asSeconds() > 1.75) {  // Change direction every 1.75 seconds
                        enemyMovingUp = !enemyMovingUp;
                        enemyMovementClock.restart();
                    }
                    if (enemyHorizontalMovementClock.getElapsedTime().asSeconds() > 2) {  // Change direction every 2 seconds
                        enemyMovingLeft = !enemyMovingLeft;
                        enemyHorizontalMovementClock.restart();
                    }
                    float moveSpeed = dragonRoarActive ? 0.6 : 1.5; //speed after dragon roar

                    // Move enemy
                    Vector2f nextPosition = enemyPetSprite.getPosition();
                    if (enemyMovingUp) {
                        nextPosition.y = nextPosition.y - moveSpeed;  // Move up
                    }
                    else {
                        nextPosition.y = nextPosition.y + moveSpeed;  // Move down
                    }

                    if (enemyMovingLeft) {
                        nextPosition.x = nextPosition.x - moveSpeed * 0.8;  // Move left
                    }
                    else {
                        nextPosition.x = nextPosition.x + moveSpeed * 0.8;  // Move right
                    }
                    enemyPetSprite.setPosition(nextPosition);

                    // Keep enemy on screen 
                    if (enemyPetSprite.getPosition().y < 100) { //Dont let enemy too far up
                        enemyPetSprite.setPosition(enemyPetSprite.getPosition().x, 100);
                        enemyMovingUp = false;  //Change direction 
                    }
                    if (enemyPetSprite.getPosition().y > 500) {  //Dont let enemy too far down
                        enemyPetSprite.setPosition(enemyPetSprite.getPosition().x, 500);
                        enemyMovingUp = true;  
                    }
                    if (enemyPetSprite.getPosition().x < 400) {  // Dont let enemy too far left
                        enemyPetSprite.setPosition(400, enemyPetSprite.getPosition().y);
                        enemyMovingLeft = false;  
                    }
                    if (enemyPetSprite.getPosition().x > 650) {  // Dont let enemy too far right
                        enemyPetSprite.setPosition(650, enemyPetSprite.getPosition().y);
                        enemyMovingLeft = true;  
                    }
                }
                //enemy fireballs
                if (!dragonRoarActive && !diveBombActive && enemyFireCool.getElapsedTime().asMilliseconds() > 500) {  // Shoot every 0.5 seconds
                    for (int i = 0; i < 50; i++) {
                        if (!enemyFireballs[i].active) {
                            enemyFireballs[i].create(enemyPetSprite.getPosition().x,enemyPetSprite.getPosition().y + 25,enemyAttack,false );
                            enemyFireCool.restart();
                            break;
                        }
                    }
                }

                // Update player fireballs
                for (int i = 0; i < 50; i++) {
                    if (playerFireballs[i].active) {
                        playerFireballs[i].update();

                        // Check if hit any obstacles
                        bool hitObstacle = false;
                        for (int j = 0; j < 2; j++) {
                            if (playerFireballs[i].shape.getGlobalBounds().intersects(Obstacles[j].getGlobalBounds())) {
                                hitObstacle = true;
                                break;
                            }
                        }
                        if (hitObstacle) {     //Deactivate if hit
                            playerFireballs[i].active = false;
                            continue;
                        }
                        // Check if hit enemy
                        if (playerFireballs[i].shape.getGlobalBounds().intersects(enemyPetSprite.getGlobalBounds())) {
                            int damageDone = playerFireballs[i].damage - 5;
                            if (damageDone < 1)
                                damageDone = 1;
                            enemyHealth = enemyHealth - damageDone;

                            playerFireballs[i].active = false;
                            // Update enemy health bar
                            float enemyHealthPercent = (float)enemyHealth / 150.0f;
                            if (enemyHealthPercent < 0) enemyHealthPercent = 0;
                            enemyHealthBar.setSize(Vector2f(50 * enemyHealthPercent, 5));
                        }
                        // Deactivate if off screen
                        else if (playerFireballs[i].shape.getPosition().x > 800) {
                            playerFireballs[i].active = false;
                        }
                    }
                }

                // Update enemy fireballs
                for (int i = 0; i < 50; i++) {
                    if (enemyFireballs[i].active) {
                        enemyFireballs[i].update();

                        // Check if hit any obstacles
                        bool hitObstacle = false;
                        for (int j = 0; j < 2; j++) {
                            if (enemyFireballs[i].shape.getGlobalBounds().intersects(Obstacles[j].getGlobalBounds())) {
                                hitObstacle = true;
                                break;
                            }
                        }
                        if (hitObstacle) {    //Deactivate if hit obstacle
                            enemyFireballs[i].active = false;
                            continue;
                        }
                        // Check if hit player 
                        if (enemyFireballs[i].shape.getGlobalBounds().intersects(playerPetSprite.getGlobalBounds())) {

                            if (!magicShieldActive) {
                                // Reduce player health 
                                int damageDone = enemyFireballs[i].damage - 5;
                                if (damageDone < 1)
                                    damageDone = 1;
                                playerHealth = playerHealth - damageDone;

                                // Update player health bar
                                float healthPercent = (float)playerHealth / (float)playerPet->gethealth();
                                if (healthPercent < 0) healthPercent = 0;
                                playerHealthBar.setSize(Vector2f(50 * healthPercent, 5));
                            }
                            else {
                                    showItemMessage("Magic Shield blocks damage!");  
                            }
                            enemyFireballs[i].active = false;
                        }
                        // Deactivate if off screen
                        else if (enemyFireballs[i].shape.getPosition().x < 0) {
                            enemyFireballs[i].active = false;
                        }
                    }
                }

                // Check for game over 
                if (playerHealth <= 0) {
                    if (phoenixRebirthAvailable && playerPet->getname() == "Phoenix") { //phoenix rebirth
                        playerHealth = playerPet->gethealth() / 2; 
                        phoenixRebirthAvailable = false; 
                        showItemMessage("Phoenix has been reborn!");

                        float healthPercent = (float)playerHealth / (float)playerPet->gethealth();
                        playerHealthBar.setSize(Vector2f(50 * healthPercent, 5));
                    }
                    else {
                        gameEnded = true;
                        gameOverText.setString("YOU LOSE!");
                        gameOverText.setFillColor(Color::Red);
                        arenaplayer->playerWins = false;
                        if (arenaplayer) {
                            arenaplayer->ShowLeaderBoard();      
                        }
                    }
                }
                else if (enemyHealth <= 0) {
                    gameEnded = true;
                    gameOverText.setString("YOU WIN!");
                    gameOverText.setFillColor(Color::Green);
                    if (arenaplayer) {
                        arenaplayer->playerWins = true;  
                        arenaplayer->levelup();
                        arenaplayer->ShowLeaderBoard();     
                    }
                }
                if (showMessage && messageClock.getElapsedTime().asSeconds() > 2.0f) {
                    showMessage = false;
                }
            }

            // Draw everything
            window.clear();
            window.draw(background);

            if (potionActive) { window.draw(healingPotionSprite); }

            window.draw(playerHealthBg);
            window.draw(playerHealthBar);
            window.draw(enemyHealthBg);
            window.draw(enemyHealthBar);

            for (int i = 0; i < 2; i++) {
                window.draw(Obstacles[i]);
            }
            window.draw(playerPetSprite);
            window.draw(enemyPetSprite);

            for (int i = 0; i < 50; i++) {
                if (playerFireballs[i].active) {
                    window.draw(playerFireballs[i].shape);
                }
            }
            for (int i = 0; i < 50; i++) {
                if (enemyFireballs[i].active) {
                    window.draw(enemyFireballs[i].shape);
                }
            }

            if (showMessage) { window.draw(messageText); }
            if (gameEnded) {
                window.draw(gameOverText);
                Text returnText;
                returnText.setFont(font);
                returnText.setString("Press Enter to return");
                returnText.setCharacterSize(24);
                returnText.setFillColor(Color::White);
                returnText.setPosition(300, 350);
                window.draw(returnText);
            }
            window.display();
        }
    }

    Guild myguild;
    Pet* guildFightPet[4];
    void guildFight(Player* player) {
        int numPets = player->getNumOfPets();
        if (numPets == 0) {
            cout << "You don't have any pets for a guild fight!" << endl;
            return;
        }
        // Player pets
        Pet* playerPets[4];
        bool playerAlive[4];
        bool abilityUsed[4][2]; //4 player with two abilities
        for (int i = 0; i < numPets; i++) {
            playerPets[i] = player->getPet(i);
            playerAlive[i] = true;
            abilityUsed[i][0] = false; 
            abilityUsed[i][1] = false; 
        }
        // Enemy pets
        Pet* enemyPets[4];
        bool enemyAlive[4];
        for (int i = 0; i < numPets; i++) {
            int randType = rand() % 4 + 1;
            enemyPets[i] = createPet(randType);
            enemyAlive[i] = true;
        }
        cout << endl <<"--- Guild Fight Begins ---"<< endl;

        while (true) {
            // Check if all player pets are dead
            bool allPlayerDead = true;
            for (int i = 0; i < numPets; i++) {
                if (playerAlive[i] && playerPets[i]->gethealth() > 0) {
                    allPlayerDead = false;
                    break;
                }
            }
            // Check if all enemy pets are dead
            bool allEnemyDead = true;
            for (int i = 0; i < numPets; i++) {
                if (enemyAlive[i] && enemyPets[i]->gethealth() > 0) {
                    allEnemyDead = false;
                    break;
                }
            }
            if (allPlayerDead) {
                cout << endl << "All your pets are dead. You lost!" << endl;
                player->playerWins = false;
                player->ShowLeaderBoard();
                break;
            }
            if (allEnemyDead) {
                cout << endl << "All enemy pets are dead. You won!" << endl;
                player->playerWins = true;
                player->levelup();
                player->ShowLeaderBoard();
                break;
            }

            cout << endl << "Your Pets:" << endl;
            for (int i = 0; i < numPets; i++) {
                cout << i + 1 << ". " << playerPets[i]->getname()<< " (Health: " << playerPets[i]->gethealth() << ")"<< (playerAlive[i] ? "" : " [Dead]") << endl;
            }
            cout << endl << "Enemy Pets:" << endl;
            for (int i = 0; i < numPets; i++) {
                cout << i + 1 << ". " << enemyPets[i]->getname()<< " (Health: " << enemyPets[i]->gethealth() << ")" << (enemyAlive[i] ? "" : " [Dead]") << endl;
            }

            // Player's turn
            cout << endl << "Your turn! Choose an action:" << endl;
            cout << "1. Attack"<<endl<<"2. Use Ability"<<endl<<"3. Use Item";
            cout << "Enter your choice (1-3): ";
            int actionChoice;
            do {
               cin >> actionChoice;
            } while ( actionChoice <1 || actionChoice>3);

            switch (actionChoice) {
            case 1: { 
                int attackerIndex;
                while (true) {
                    cout << endl<<"Select your pet to attack (1-" << numPets << "): ";
                    cin >> attackerIndex;
                    attackerIndex--;
                    if (attackerIndex >= 0 && attackerIndex < numPets && playerAlive[attackerIndex]) break;
                    cout << "Invalid selection. Try again." << endl;
                }
                // Select enemy pet
                int targetIndex;
                while (true) {
                    cout << "Select enemy pet to attack (1-" << numPets << "): ";
                    cin >> targetIndex;
                    targetIndex--;
                    if (targetIndex >= 0 && targetIndex < numPets && enemyAlive[targetIndex]) break;
                    cout << "Invalid selection. Try again." << endl;
                }
                // Perform attack
                int damage = playerPets[attackerIndex]->getattackpower();
                int enemyHealth = enemyPets[targetIndex]->gethealth();
                enemyHealth = enemyHealth - damage;
                enemyPets[targetIndex]->sethealth(enemyHealth);

                cout << playerPets[attackerIndex]->getname() << " attacks "<< enemyPets[targetIndex]->getname()<< " for " << damage << " damage!" << endl;
                if (enemyPets[targetIndex]->gethealth() <= 0) {
                    cout << enemyPets[targetIndex]->getname() << " has died"<<endl;
                    enemyAlive[targetIndex] = false;
                }
                break;
            }
            case 2: { // Use Ability
                
                int petIndex;
                while (true) {
                    cout << endl<<"Select your pet to use ability (1-" << numPets << "): ";
                    cin >> petIndex;
                    petIndex--;
                    if (petIndex >= 0 && petIndex < numPets && playerAlive[petIndex]) break;
                    cout << "Invalid selection. Try again." << endl;
                }

                cout << "Available abilities:"<<endl;
                cout << "1. " << playerPets[petIndex]->getAbility(0)->getName() << (abilityUsed[petIndex][0] ? " (Used)" : "") << endl;
                cout << "2. " << playerPets[petIndex]->getAbility(1)->getName()<< (abilityUsed[petIndex][1] ? " (Used)" : "") << endl;

                int abilityChoice;
                cout << "Select ability to use (1-2): ";
                cin >> abilityChoice;
                abilityChoice--;

                if (abilityChoice >= 0 && abilityChoice < 2 && !abilityUsed[petIndex][abilityChoice]) {
                    // Use ability
                    if (playerPets[petIndex]->useAbility(abilityChoice)) {
                        abilityUsed[petIndex][abilityChoice] = true;
                        cout << "Used " << playerPets[petIndex]->getAbility(abilityChoice)->getName() << endl;
                    }
                }
                else {
                    cout << "Invalid ability selection or ability already used"<<endl;
                }
                break;
            }
            case 3: { // Use Item
                player->checkInventory();

                cout << "Enter item number to use (1-" << player->getInventory()->getNumberOfItems() << "): ";
                int itemIndex;
                cin >> itemIndex;
                itemIndex--;

                if (itemIndex >= 0 && itemIndex < player->getInventory()->getNumberOfItems()) {
                    Item* item = player->getInventory()->getItemByIndex(itemIndex);
                    if (item) {
                        // Select pet to use item on
                        cout << "Select pet to use item on (1-" << numPets << "): ";
                        int targetPet;
                        cin >> targetPet;
                        targetPet--;

                        if (targetPet >= 0 && targetPet < numPets && playerAlive[targetPet]) {
                            if (item->use(playerPets[targetPet])) {
                                cout << "Used " << item->getname() << " on " << playerPets[targetPet]->getname() << endl;
                                player->getInventory()->removeItem(item->getname());
                            }
                        }
                        else {
                            cout << "Invalid pet selection"<<endl;
                        }
                    }
                }
                else {
                    cout << "Invalid item selection!"<<endl;
                }
                break;
            }
            default:
                cout << "Invalid action choice"<<endl;
                continue;
            }

            // Enemy turn
            for (int i = 0; i < numPets; i++) {
                if (enemyAlive[i]) {
                    int targetIndex = -1;
                    for (int j = 0; j < numPets; j++) {
                        if (playerAlive[j]) {
                            targetIndex = j;
                            break;
                        }
                    }
                    if (targetIndex != -1) {
                        if (rand() % 100 < 30) { //30% chance of using ability
                            int abilityChoice = rand() % 2;
                            if (enemyPets[i]->useAbility(abilityChoice)) {
                                cout << enemyPets[i]->getname() << " uses "<< enemyPets[i]->getAbility(abilityChoice)->getName() << "!\n";
                                continue;
                            }
                        }
                          // Regular attack
                        int damage = enemyPets[i]->getattackpower();
                        int newHealth = playerPets[targetIndex]->gethealth() - damage;
                        playerPets[targetIndex]->sethealth(newHealth);

                        cout << enemyPets[i]->getname() << " attacks " << playerPets[targetIndex]->getname()<< " for " << damage << " damage"<<endl;

                        if (playerPets[targetIndex]->gethealth() <= 0) {
                            cout << playerPets[targetIndex]->getname() << " is dead"<<endl;
                            playerAlive[targetIndex] = false;
                        }
                    }
                }
            }
        }
    }

};
class FileHandeling {
public:
    void saveGame(Player* player, string fileName) {
        cout << endl << "Saving Game" << endl;
        ofstream myfile;
        myfile.open(fileName);
        if (!myfile.is_open()) {
            cout << endl << "Unable to open file" << endl;
            return;
        }
        myfile << *player; //save player
        for (int i = 0; i < 4; i++) {
            Pet* pet = player->getPet(i);
            if (pet != nullptr){
                myfile << "Pet " << i + 1 << ":";
                myfile << *pet;
            }
        }
        myfile.close();
        cout << "Game save successfullly to " << fileName << endl;
    }
    void loadGame(Player* player, string fileName) {
        cout << "\nLoading Game" << endl;
        ifstream myfile;
        myfile.open(fileName);
        if (!myfile.is_open()) {
            cout << "\nUnable to open file" << endl;
            return;
        }
        myfile >> *player;
        for (int i = 0; i < 4; i++) {
            string s;
            getline(myfile, s);
            Pet* pet = player->getPet(i);
            if (pet != nullptr) {
                myfile >> *pet;
            }
        }
        myfile.close();
        cout << "Game loaded successfully from " << fileName << endl;
    }

};

int main() {
    Guild myGuild;
    Player player("Umar");
    Shop myShop("Magical Shop");
    Arena arena1;

    int windowWidth = 800;
    int windowHeight = 600;
    RenderWindow window(VideoMode(windowWidth, windowHeight), "============ Siddeki's PET KINGDOM ============");

    if (loadBackgroundMusic()) { backgroundMusic.play(); } //background Music
    loadSoundEffects();

    // Load background image
    Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("background.png")) {
        cout << "Failed to load background image!" << endl;
    }

    Sprite backgroundSprite(backgroundTexture);
    float scaleX = static_cast<float>(windowWidth) / backgroundTexture.getSize().x;      //fit the window
    float scaleY = static_cast<float>(windowHeight) / backgroundTexture.getSize().y;
    backgroundSprite.setScale(scaleX, scaleY);
    
    Font font;  //load font
    if (!font.loadFromFile("candyman-nrdq1.ttf")) {
        cout << "Failed to load font!" << endl;
    }
  
    string labels[] = { "1. Adopt Pet","2. View Pet","3. Inventory","4. Shop","5. Guild Management","6. Arena","7. Training Camp","8. Load Game","9. Save & Exit" };
    RectangleShape buttons[9];
    Text texts[9];

    for (int i = 0; i < 9; ++i) {
        buttons[i].setSize({ 180, 50 }); 
        buttons[i].setPosition(420, 30 + i * 60);
        buttons[i].setFillColor(Color::Magenta);

        texts[i].setFont(font);
        texts[i].setString(labels[i]);
        texts[i].setCharacterSize(24);
        texts[i].setFillColor(Color::Black);
        texts[i].setPosition(430, 35 + i * 60);
    }

    // Main game loop
    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                // Get mouse position
                float mouseX = window.mapPixelToCoords(Mouse::getPosition(window)).x;
                float mouseY = window.mapPixelToCoords(Mouse::getPosition(window)).y;

                for (int i = 0; i < 9; ++i) {
                    // Check if mouse position is inside a button
                    float buttonX = buttons[i].getPosition().x;
                    float buttonY = buttons[i].getPosition().y;
                    float buttonWidth = buttons[i].getSize().x;
                    float buttonHeight = buttons[i].getSize().y;
                    bool petAdded = false;
                    // Manual check for button bounds 
                    if (mouseX >= buttonX && mouseX <= buttonX + buttonWidth && mouseY >= buttonY && mouseY <= buttonY + buttonHeight) {
                        menuClickSound.play();// play click soundeffect

                        switch (i + 1) {
                        case 1: // Adopt Pet
                            cout << endl << "=== Adopt a Pet ===" << endl << "1. Dragon" << endl << "2. Phoenix" << endl << "3. Unicorn" << endl << "4. Graffin" << endl;
                            do {
                                cout << "Enter your choice: ";
                                int petChoice;
                                cin >> petChoice;
                                if (petChoice >= 1 && petChoice <= 4) {
                                    Pet* newPet = createPet(petChoice);
                                    if (newPet) {
                                        player.addpet(newPet);
                                        petAdded = true;
                                    }
                                }
                                else {
                                    cout << "Invalid pet choice!" << endl;
                                    petAdded = false;
                                }
                            } while (!petAdded);
                            break;

                        case 2: // View Pet
                            player.displaydetailedPets();
                        case 3: // Inventory
                            player.checkInventory();
                            break;
                        case 4: // Shop
                            myShop.displayItems();
                            cout << "1 to buy | 0 to exit: ";
                            int shopOpt;
                            cin >> shopOpt;
                            if (shopOpt == 1) {
                                cout << "Enter item number to buy (1-4), or 0 to cancel: ";
                                int choice;
                                cin >> choice;
                                if (choice >= 1 && choice <= 4) {
                                    myShop.buyItem(&player, choice);
                                }
                            }
                            break;

                        case 5: // Guild Management
                            cout << endl << "=== Guild Management ===" << endl;
                            cout << "1. Add Pet to Guild" << endl;
                            cout << "2. Remove Pet from Guild" << endl;
                            cout << "3. Assign Role to Pet" << endl;
                            cout << "4. View Guild Members" << endl;
                            cout << "Enter your choice: ";
                            int guildChoice;
                            cin >> guildChoice;

                            switch (guildChoice) {
                            case 1:
                                player.displaypet();
                                cout << "Enter pet number to add to Guild: ";
                                int petAdd;
                                cin >> petAdd;
                                if (petAdd >= 1 && petAdd <= player.getNumOfPets()) {
                                    myGuild.addMember(player.getPet(petAdd - 1));
                                }
                                else {
                                    cout << "Invalid pet index!" << endl;
                                }
                                break;

                            case 2:
                                myGuild.displayMembers();
                                cout << "Enter pet number to remove from Guild: ";
                                int petRemove;
                                cin >> petRemove;
                                if (petRemove >= 1 && petRemove <= player.getNumOfPets()) {
                                    myGuild.removeMember(player.getPet(petRemove - 1));
                                }
                                else {
                                    cout << "Invalid pet index!" << endl;
                                }
                                break;

                            case 3:
                                myGuild.displayMembers();
                                cout << "Enter pet number to assign role: ";
                                int petRole;
                                cin >> petRole;
                                cin.ignore();
                                if (petRole >= 1 && petRole <= player.getNumOfPets()) {
                                    cout << "Enter role to assign: ";
                                    string role;
                                    getline(cin, role);
                                    myGuild.assignRole(player.getPet(petRole - 1), role);
                                }
                                else {
                                    cout << "Invalid pet index!" << endl;
                                }
                                break;

                            case 4:
                                myGuild.displayMembers();
                                break;
                            }
                            break;

                        case 6: // Arena
                            cout << "1. 1 vs 1" << endl << "2. 2 vs 2" << endl << "3. Guild vs Guild" << endl;
                            int arenaTypeChoice;
                            cin >> arenaTypeChoice;
                            switch (arenaTypeChoice) {
                            case 1:
                                if (player.getNumOfPets() > 0) {
                                    cout << endl<<"=== Enter the Arena ==="<<endl;
                                    player.displaypet();
                                    cout << "Select a pet for battle (1-" << player.getNumOfPets() << "): ";
                                    int arenaPetChoice;
                                    cin >> arenaPetChoice;
                                    if (arenaPetChoice >= 1 && arenaPetChoice <= player.getNumOfPets()) {
                                        Pet* selectedPet = player.getPet(arenaPetChoice - 1);
                                        arena1.loadArena(selectedPet, &player);
                                        arena1.run();
                                    }
                                    else {
                                        cout << "Invalid pet selection!" << endl;
                                    }
                                }
                                else {
                                    cout << "You don't have any pets to battle with!" << endl;
                                }
                                break;
                            case 2:
                                cout << "2 vs 2 coming soon InshaAllah" << endl;
                                break;
                            case 3:
                                arena1.guildFight(&player);
                                break;
                            default:
                                cout << "Invalid arena type choice!" << endl;
                                break;
                            }
                            break;

                        case 7: // Training Camp

                            if (player.getNumOfPets() > 0) {
                                cout << "===Training Camp===" << endl;
                                player.displaypet();
                                cout << "Select a pet for training (1-" << player.getNumOfPets() << "): ";
                                int trainingPetChoice;
                                cin >> trainingPetChoice;
                                if (trainingPetChoice >= 1 && trainingPetChoice <= player.getNumOfPets()) {
                                    Pet* selectedPet = player.getPet(trainingPetChoice - 1);
                                    TrainingCamp trainingCamp;
                                    trainingCamp.trainingPet(selectedPet);
                                }
                                else {
                                    cout << "Invalid pet selection!" << endl;
                                }
                            }
                            else {
                                cout << "You don't have any pets to train!" << endl;
                            }
                            break;

                        case 8: // Load Game
                            {
                                FileHandeling fileHandler;
                                cout << "Enter save file name: ";
                                string fileName;
                                cin >> fileName;
                                fileHandler.loadGame(&player, fileName);
                            }
                            break;

                        case 9: // Save & Exit
                            {
                                FileHandeling fileHandler;
                                cout << "Enter save file name: ";
                                string fileName;
                                cin >> fileName;
                                fileHandler.saveGame(&player, fileName);
                                window.close();
                            }
                            break;

                        default:
                            cout << "Invalid button selection!" << endl;
                            break;
                        }
                    }
                }
            }
        }
        window.clear();
        window.draw(backgroundSprite);
        for (int i = 0; i < 9; ++i) {
            window.draw(buttons[i]);
            window.draw(texts[i]);
        }
        window.display();
    }

    return 0;
} 
//Alhumdulillah finish