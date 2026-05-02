#include <iostream>
using namespace std;

struct Item
{
    float weight;
    float profit;
    float ratio;
};

int main()
{
    int n;
    float w;
    cout << "Enter number of items: ";
    cin >> n;
    cout << "Enter knapsack capacity: ";
    cin >> w;
    Item items[100];
    for (int i=0; i<n; i++)
    {
        cin >> items[i].weight >> items[i].profit;
        items[i].ratio = items[i].profit/items[i].weight;
    }

    for (int i=0; i<n-1; i++)
    {
        for (int j=0; j<n-i-1; j++)
        {
            if (items[j].ratio<items[j+1].ratio)
            {
                Item temp=items[j];
                items[j]=items[j+1];
                items[j+1]=temp;
            }
        }
    }

    float totalProfit=0;
    float capacity=w;
    int wholeCount=0;
    int fracCount=0;

    for (int i=0; i<n && capacity>0; i++)
    {
        if (items[i].weight<=capacity)
        {
            totalProfit+=items[i].profit;
            capacity-=items[i].weight;
            wholeCount++;
        }
        else
        {
            totalProfit+=items[i].profit*(capacity/items[i].weight);
            fracCount=1;
            capacity=0;
        }
    }

    totalProfit=(int)(totalProfit*100+0.5f)/100.0f;

    cout << "\nMaximum Total Profit: " << totalProfit << endl;
    cout << "Whole items taken: " << wholeCount << endl;
    cout << "Fractional items taken: " << fracCount << endl;

    return 0;
}
