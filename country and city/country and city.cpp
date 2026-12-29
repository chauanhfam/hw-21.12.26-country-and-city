#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

int main()
{
    map<string, vector<string>> countries;
    int choice;
    do
    {
        cout << "\nCOUNTRIES AND CITIES" << endl;
        cout << "1. Load data from file" << endl;
        cout << "2. Save data to file" << endl;
        cout << "3. Search cities by country" << endl;
        cout << "4. Replace city name" << endl;
        cout << "5. Add a city" << endl;
        cout << "6. Add a country" << endl;
        cout << "7. Delete a city" << endl;
        cout << "8. Delete a country" << endl;
        cout << "9. Count cities in a country" << endl;
        cout << "10. Show all countries" << endl;
        cout << "11. Count all cities" << endl;
        cout << "0. Exit" << endl;

        cout << "Choose: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case 1:
        {
            ifstream inputFile("countries.txt");

            if (!inputFile.is_open())
            {
                cout << "File not found." << endl;
                break;
            }

            string country;
            string city;

            while (getline(inputFile, country, '|') && getline(inputFile, city))
            {
                countries[country].push_back(city);
            }
            inputFile.close();
            cout << "Data loaded." << endl;
            break;
        }

        case 2:
        {
            ofstream outputFile("countries.txt");

            for (auto item : countries)
            {
                for (string city : item.second)
                {
                    outputFile << item.first << "|" << city << endl;
                }
            }

            outputFile.close();

            cout << "Data saved." << endl;
            break;
        }

        case 3:
        {
            string country;

            cout << "Enter country: ";
            getline(cin, country);

            auto it = countries.find(country);

            if (it != countries.end())
            {
                cout << "Cities in " << country << ":" << endl;

                for (string city : it->second)
                {
                    cout << city << endl;
                }
            }
            else
            {
                cout << "Country not found." << endl;
            }
            break;
        }
        case 4:
        {
            string country;
            string oldCity;
            string newCity;

            cout << "Enter country: ";
            getline(cin, country);

            auto it = countries.find(country);
            if (it == countries.end())
            {
                cout << "Country not found." << endl;
                break;
            }
            cout << "Enter old city name: ";
            getline(cin, oldCity);
            cout << "Enter new city name: ";
            getline(cin, newCity);

            auto cityIt = find_if(it->second.begin(),it->second.end(),
                [&](const string& city)
                {
                    return city == oldCity;
                });

            if (cityIt != it->second.end())
            {
                *cityIt = newCity;
                cout << "City name replaced." << endl;
            }
            else
            {
                cout << "City not found." << endl;
            }

            break;
        }

        case 5:
        {
            string country;
            string city;

            cout << "Enter country: ";
            getline(cin, country);

            cout << "Enter city: ";
            getline(cin, city);

            countries[country].push_back(city);

            cout << "City added." << endl;
            break;
        }

        case 6:
        {
            string country;

            cout << "Enter country name: ";
            getline(cin, country);

            if (countries.find(country) == countries.end())
            {
                countries[country] = vector<string>();
                cout << "Country added." << endl;
            }
            else
            {
                cout << "Country already exists." << endl;
            }

            break;
        }
        case 7:
        {
            string country;
            string city;

            cout << "Enter country: ";
            getline(cin, country);

            auto it = countries.find(country);
            if (it == countries.end())
            {
                cout << "Country not found." << endl;
                break;
            }
            cout << "Enter city to delete: ";
            getline(cin, city);
            int oldSize = it->second.size();
            it->second.erase(remove_if(it->second.begin(),it->second.end(),
                    [&](const string& currentCity)
                    {
                        return currentCity == city;
                    }),
                it->second.end());

            if (it->second.size() < oldSize)
            {
                cout << "City deleted." << endl;
            }
            else
            {
                cout << "City not found." << endl;
            }
            break;
        }
        case 8:
        {
            string country;

            cout << "Enter country to delete: ";
            getline(cin, country);

            if (countries.erase(country) > 0)
            {
                cout << "Country deleted." << endl;
            }
            else
            {
                cout << "Country not found." << endl;
            }
            break;
        }
        case 9:
        {
            string country;

            cout << "Enter country: ";
            getline(cin, country);

            auto it = countries.find(country);
            if (it != countries.end())
            {
                cout << "Number of cities: "
                    << it->second.size() << endl;
            }
            else
            {
                cout << "Country not found." << endl;
            }

            break;
        }

        case 10:
        {
            if (countries.empty())
            {
                cout << "No countries available." << endl;
                break;
            }
            cout << "List of countries:" << endl;

            for_each(countries.begin(),countries.end(),
                [](const pair<const string, vector<string>>& item)
                {
                    cout << item.first << endl;
                });
            break;
        }

        case 11:
        {
            int total = 0;

            for_each(countries.begin(),countries.end(),
                [&](const pair<const string, vector<string>>& item)
                {
                    total += item.second.size();
                });

            cout << "Total number of cities: " << total << endl;

            break;
        }
        case 0:
        {
            cout << "Program finished." << endl;
            break;
        }
        default:
        {
            cout << "Wrong choice." << endl;
        }
        }
    } while (choice != 0);

    return 0;
}
