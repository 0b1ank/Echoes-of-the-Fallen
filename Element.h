#ifndef ELEMENT_H
#define ELEMENT_H

#include <string>

using std::string;

class Element {
    private:
        string type;
        string weakness;
        string strength;

    public:
        Element();
        Element(const string& type, const string& weakness, const string& strength);

        string getType() const;
        string getWeakness() const;
        string getStrength() const;

        double getDamageMultiplier(const Element& other) const;

        void setElement(string elementType);
};

#endif // ELEMENT_H