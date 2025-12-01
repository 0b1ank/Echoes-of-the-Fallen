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

        void setType(string t);
        void setWeakness(string w);
        void setStrength(string s);

        void setFire();
        void setWater();
        void setEarth();
        void setAir();
        void setLight();
        void setDark();

        bool isFire() const;
        bool isWater() const;
        bool isEarth() const;
        bool isAir() const;
        bool isLight() const;
        bool isDark() const;

        double getDamageMultiplier(const Element& other) const;

        void setElement(string elementType);
};

#endif // ELEMENT_H