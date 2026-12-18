#pragma once

class Coordinates {
    int x;
    int y;
public:
    Coordinates(int px, int py);
    bool operator==(const Coordinates& other) const;
    int getX() const;
    int getY() const; 
    int distanceTo(const Coordinates& other) const;
};