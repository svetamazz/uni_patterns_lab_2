#include <iostream>
#include <vector>
#include <string>

using namespace std;

enum MetalType {
    GOLD,
    SILVER
};

// Абстрактний базовий клас для ювелірних виробів
class JewelryItem {
protected:
    string itemType;
    MetalType metal;
    double weight;
    double complexity;

    const double GOLD_PRICE = 2000.0;
    const double SILVER_PRICE = 30.0;
    const double WORK_COST = 500.0;

public:
    JewelryItem(const string& type, MetalType metalType, double itemWeight, double itemComplexity)
        : itemType(type), metal(metalType), weight(itemWeight), complexity(itemComplexity) {}
    
    // Розрахунок вартості на основі металу, ваги та складності
    double calculateCost() const {
        double metalPrice = (metal == GOLD) ? GOLD_PRICE : SILVER_PRICE;
        return (metalPrice * weight) + (WORK_COST * complexity);
    }
    
    string getDescription() const {
        string materialName = (metal == GOLD) ? "золото" : "срібло";
        return itemType + " - Матеріал: " + materialName + ", " +
               "Вага: " + to_string(weight) + "г, " +
               "Складність: " + to_string(complexity) + ", " +
               "Вартість: " + to_string(calculateCost()) + " грн";
    }
    
    string getItemType() const { return itemType; }
    MetalType getMetal() const { return metal; }
    double getWeight() const { return weight; }
    double getComplexity() const { return complexity; }
};

// Конкретні класи виробів
class Earrings : public JewelryItem {
public:
    Earrings(MetalType metal, double weight, double complexity)
        : JewelryItem("Сережки", metal, weight, complexity) {}
};

class Ring : public JewelryItem {
public:
    Ring(MetalType metal, double weight, double complexity)
        : JewelryItem("Каблучка", metal, weight, complexity) {}
};

class Chain : public JewelryItem {
public:
    Chain(MetalType metal, double weight, double complexity)
        : JewelryItem("Ланцюжок", metal, weight, complexity) {}
};

class Pendant : public JewelryItem {
public:
    Pendant(MetalType metal, double weight, double complexity)
        : JewelryItem("Підвіска", metal, weight, complexity) {}
};

class Bracelet : public JewelryItem {
public:
    Bracelet(MetalType metal, double weight, double complexity)
        : JewelryItem("Браслет", metal, weight, complexity) {}
};

// Абстрактна фабрика
class JewelryFactory {
protected:
    MetalType metalType;
    
public:
    JewelryFactory(MetalType metal) : metalType(metal) {}
    virtual ~JewelryFactory() {}
    
    JewelryItem* createEarrings(double weight, double complexity) {
        return new Earrings(metalType, weight, complexity);
    }
    
    JewelryItem* createRing(double weight, double complexity) {
        return new Ring(metalType, weight, complexity);
    }
    
    JewelryItem* createChain(double weight, double complexity) {
        return new Chain(metalType, weight, complexity);
    }
    
    JewelryItem* createPendant(double weight, double complexity) {
        return new Pendant(metalType, weight, complexity);
    }
    
    JewelryItem* createBracelet(double weight, double complexity) {
        return new Bracelet(metalType, weight, complexity);
    }
    
    MetalType getMetalType() const {
        return metalType;
    }
};

// Конкретна фабрика для золотих виробів
class GoldJewelryFactory : public JewelryFactory {
public:
    GoldJewelryFactory() : JewelryFactory(GOLD) {}
};

// Конкретна фабрика для срібних виробів
class SilverJewelryFactory : public JewelryFactory {
public:
    SilverJewelryFactory() : JewelryFactory(SILVER) {}
};

// Клас каталогу ювелірних виробів
class JewelryCatalog {
private:
    vector<JewelryItem*> goldItems;
    vector<JewelryItem*> silverItems;
    
public:
    ~JewelryCatalog() {
        for (int i = 0; i < goldItems.size(); i++) {
            delete goldItems[i];
        }
        for (int i = 0; i < silverItems.size(); i++) {
            delete silverItems[i];
        }
    }
    
    void addItem(JewelryItem* item) {
        if (item->getMetal() == GOLD) {
            goldItems.push_back(item);
        } else {
            silverItems.push_back(item);
        }
    }
    
    void displayCatalogByMetal(MetalType metal) const {
        const vector<JewelryItem*>& items = (metal == GOLD) ? goldItems : silverItems;
        string title = (metal == GOLD) ? "ЗОЛОТИХ" : "СРІБНИХ";
        
        cout << "\n=== КАТАЛОГ " << title << " ВИРОБІВ ===\n";
        for (int i = 0; i < items.size(); i++) {
            cout << (i + 1) << ". " << items[i]->getDescription() << "\n";
        }
    }
};

// Функція для створення виробів за допомогою фабрики
void createItemsWithFactory(JewelryCatalog& catalog, JewelryFactory* factory) {
    catalog.addItem(factory->createEarrings(3.5, 1.2));
    catalog.addItem(factory->createRing(2.1, 0.8));
    catalog.addItem(factory->createChain(5.7, 1.5));
    catalog.addItem(factory->createPendant(1.8, 2.0));
    catalog.addItem(factory->createBracelet(8.2, 1.8));
}

int main() {
    JewelryCatalog catalog;
    
    JewelryFactory* goldFactory = new GoldJewelryFactory();
    JewelryFactory* silverFactory = new SilverJewelryFactory();
    
    createItemsWithFactory(catalog, goldFactory);
    createItemsWithFactory(catalog, silverFactory);
    
    catalog.displayCatalogByMetal(GOLD);
    catalog.displayCatalogByMetal(SILVER);

    delete goldFactory;
    delete silverFactory;
    
    return 0;
}