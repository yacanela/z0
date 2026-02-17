#pragma once
#include <iostream>
using namespace std;


namespace MyNamespace
{
    class Box
    {
    private:
        int length;
        int width;
        int height;
        double weight;
        int value;    

    public:
        Box(int l, int w, int h, double wt, int val);
        Box();

        int getLength() const;
        int getWidth() const;
        int getHeight() const;
        double getWeight() const;
        int getValue() const;
        int getVolume() const;

        void setLength(int l);
        void setWidth(int w);
        void setHeight(int h);
        void setWeight(double wt);
        void setValue(int val);

        bool operator==(const Box& other) const;

        friend  istream& operator>>( istream& is, Box& box);
        friend  ostream& operator<<( ostream& os, const Box& box);
    };


    long long totalValue(const Box boxes[], int size);

    bool totalDimensionsLessOrEqual(const Box boxes[], int size, int limit);

    double maxWeightForVolume(const Box boxes[], int size, long long maxV);

    bool canNestAll(const Box boxes[], int size);
}