#include <iostream>
#include <fstream>
#include <conio.h> //getche, not part of c++
#include <cctype> //toupper
#include <cstring> // strcmp, strcpy

using namespace std;

const int ATHLETES_SIZE = 6;
const int DISCIPLINES_SIZE = 5;

char disciplines[DISCIPLINES_SIZE][20] = {
	"Sprint 200m",
	"Relay 4x400m",
	"Gullet Push",
	"Pole Jump",
	"Triple Jump"
};


struct Athlete
{
	char name[20];
	char country[20];

	int discipline; // discipline index from disciplines array;

	int age;
	int best_career_score;
	int best_year_score;
	int world_cup_participations;

	int num;
	int result;
	int rank;
	int points;
};


struct CountryAthletes
{
	char country[20];
	int total_points;

	Athlete athletes[ATHLETES_SIZE * DISCIPLINES_SIZE]; // all athlets can be from the same country
	int country_athletes_count;
};


void add(Athlete discipline_athletes[][ATHLETES_SIZE], int &athletes_count);
void add_multiple(Athlete discipline_athletes[][ATHLETES_SIZE], int &athletes_count);
void print_athletes(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count);
void conduct_competition(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count);
void medal_table(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count, CountryAthletes country_athletes[], int &countries_count);
void athletes_queries(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count, CountryAthletes country_athletes[], int countries_count);
void athletes_by_age(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count);
void athletes_by_name(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count);
void max_olympic_participations(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count);
void max_athletes_count(CountryAthletes country_athletes[], int countries_count);
void save_athletes(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count);
void load_athletes(Athlete discipline_athletes[][ATHLETES_SIZE], int &athletes_count);

int main()
{
	Athlete discipline_athletes[DISCIPLINES_SIZE][ATHLETES_SIZE];
	int athletes_count = 0;

	CountryAthletes country_athletes[DISCIPLINES_SIZE*ATHLETES_SIZE]; // each athlete can be from different country
	int countries_count = 0;

	char choice;
	char continue_;

	do
	{
		system("cls");
		cout << "                MENU" << endl << endl;
		cout << "1 - Add an athlete" << endl;
		cout << "2 - Add multiple athletes" << endl;
		cout << "3 - Print all athletes" << endl;
		cout << "4 - Conducting a competition" << endl;
		cout << "5 - Medal table" << endl;
		cout << "6 - Athlete Query" << endl;
		cout << "S - Save data to file" << endl;
		cout << "L - Load data from file" << endl;
		cout << "Q - Quit" << endl;
		cout << endl;
		cout << "Your choice: ";

		choice = _getch();
		choice = toupper(choice); // convert to uppercase
		cout << choice;

		switch (choice)
		{
		case '1':
			do
			{
				add(discipline_athletes, athletes_count);
				cout << endl << "Add another Y/N: ";

				continue_ = _getch();
				continue_ = toupper(continue_); // convert to uppercase
				cout << continue_;

			} while (continue_ == 'Y');
			break;
		case '2':
			add_multiple(discipline_athletes, athletes_count);
			break;
		case '3':
			print_athletes(discipline_athletes, athletes_count);
			break;
		case '4':
			conduct_competition(discipline_athletes, athletes_count);
			break;
		case '5':
			medal_table(discipline_athletes, athletes_count, country_athletes, countries_count);
			break;
		case '6':
			athletes_queries(discipline_athletes, athletes_count, country_athletes, countries_count);
			break;
		case 'S':
			save_athletes(discipline_athletes, athletes_count);
			break;
		case 'L':
			load_athletes(discipline_athletes, athletes_count);
			break;
		case 'Q':
			break;
		default:
			cout << endl << "Invalid choice. Press any key to continue." << endl;
			_getch();
		}

		cout << endl;

	} while (choice != 'Q');


	return 0;
}

void add(Athlete discipline_athletes[][ATHLETES_SIZE], int &athletes_count)
{
	int i;

	Athlete athlete;

	system("cls");

	if (athletes_count == ATHLETES_SIZE)
	{
		cout << "Can not add athelete. There are already " << ATHLETES_SIZE << " athletes" << endl;
		cout << endl << "Press any key to continue";
		_getch();
	}
	else
	{
		for (i = 0; i < DISCIPLINES_SIZE; i++)
		{
			cout << "--- Add Athlete in " << disciplines[i] << " ---" << endl << endl;

			athlete.num = (i + 1) * 100 + athletes_count; // 100, 101, ... 200, 201, ... , ...

			// set result, rank and points to 0 so if we print the athletes before conducting a competiotion they have no points, rank and result.
			athlete.result = 0;
			athlete.rank = 0;
			athlete.points = 0;

			athlete.discipline = i; // discipline index;

			cout << "Name: ";
			cin.getline(athlete.name, 20);

			cout << "Country: ";
			cin.getline(athlete.country, 20);

			cout << "Age: ";
			cin >> athlete.age;

			cout << "Best career score: ";
			cin >> athlete.best_career_score;

			cout << "Best year score: ";
			cin >> athlete.best_year_score;

			cout << "Olympic participations: ";
			cin >> athlete.world_cup_participations;

			cin.ignore(); // clears/ignores the <Enter> from the stream, because after this we read with cin.getline 

			cout << endl << endl;

			discipline_athletes[i][athletes_count] = athlete;
		}

		athletes_count++;
	}
}

void add_multiple(Athlete discipline_athletes[][ATHLETES_SIZE], int &athletes_count)
{
	int count;
	int i;

	system("cls");

	cout << "How many athlets do you want to add per discipline: ";
	cin >> count;

	cin.ignore(); // clears/ignores the <Enter> from the stream, because after this we read with cin.getline

	for (i = 0; i < count; i++)
	{
		add(discipline_athletes, athletes_count);
	}

}

void print_athletes(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count)
{
	int i, j;

	for (i = 0; i < DISCIPLINES_SIZE; i++)
	{
		system("cls");
		cout << "Athletes " << disciplines[i] << endl << endl;

		for (j = 0; j < athletes_count; j++)
		{
			cout << "Name: " << discipline_athletes[i][j].name << endl;
			cout << "Number: " << discipline_athletes[i][j].num << endl;
			cout << "Country: " << discipline_athletes[i][j].country << endl;
			cout << "Age: " << discipline_athletes[i][j].age << endl;
			cout << "Best Career Score: " << discipline_athletes[i][j].best_career_score << endl;
			cout << "Best Result Score: " << discipline_athletes[i][j].best_year_score << endl;
			cout << "Result: " << discipline_athletes[i][j].result << endl;
			cout << "Rank: " << discipline_athletes[i][j].rank << endl;
			cout << "Points: " << discipline_athletes[i][j].points << endl;
			
			cout << endl;
		}

		cout << endl << "Press any key to continue.";
		_getch();
	}

}

void conduct_competition(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count)
{
	int i, j, discipline, result;

	system("cls");

	for (i = 0; i < DISCIPLINES_SIZE; i++)
	{
		for (j = 0; j < athletes_count; j++)
		{
			Athlete athlete = discipline_athletes[i][j];

			if (rand() % 100 < 5)
			{
				result = 0;
			}
			else
			{
				int from = (int)(athlete.best_year_score * 0.8);
				int to = (int)(athlete.best_career_score * 1.1);
				int range = to - from;

				result = rand() % range + from;
			}

			athlete.result = result;

			discipline_athletes[i][j] = athlete;
		}
	}


	//sort all disciplines by result
	for (discipline = 0; discipline < DISCIPLINES_SIZE; discipline++)
	{
		for (i = 0; i < athletes_count - 1; i++)
		{
			for (j = 0; j < athletes_count - i - 1; j++)
			{
				if (discipline_athletes[discipline][j].result < discipline_athletes[discipline][j + 1].result)
				{
					Athlete temp = discipline_athletes[discipline][j];
					discipline_athletes[discipline][j] = discipline_athletes[discipline][j + 1];
					discipline_athletes[discipline][j + 1] = temp;
				}
			}
		}
	}

	// set ranks and points
	for (discipline = 0; discipline < DISCIPLINES_SIZE; discipline++)
	{
		for (i = 0; i < athletes_count; i++)
		{
			discipline_athletes[discipline][i].rank = i + 1;
			switch (i + 1)
			{
			case 1:
				discipline_athletes[discipline][i].points = 30;
				break;
			case 2:
				discipline_athletes[discipline][i].points = 20;
				break;
			case 3:
				discipline_athletes[discipline][i].points = 10;
				break;
			case 4:
				discipline_athletes[discipline][i].points = 8;
				break;
			case 5:
				discipline_athletes[discipline][i].points = 6;
				break;
			case 6:
				discipline_athletes[discipline][i].points = 4;
				break;
			default:
				discipline_athletes[discipline][i].points = 0;
				break;
			}
		}
	}

	cout << "Competition completed!" << endl << endl << "Press any key to continue.";
	_getch();
}

void medal_table(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count, CountryAthletes country_athletes[], int &countries_count)
{
	int discipline, i, j;
	char country[20];

	bool found_match;

	system("cls");
	cout << "Competition results:" << endl << endl;


	//init countries count to 0
	countries_count = 0;
	//transfr results with ranking and points to country arr
	for (discipline = 0; discipline < DISCIPLINES_SIZE; discipline++)
	{
		for (i = 0; i < athletes_count; i++)
		{
			strcpy_s(country, discipline_athletes[discipline][i].country);
			found_match = false;
			for (j = 0; j < countries_count; j++)
			{
				if (strcmp(country, country_athletes[j].country) == 0)
				{
					found_match = true;
					country_athletes[j].athletes[country_athletes[j].country_athletes_count] = discipline_athletes[discipline][i];
					country_athletes[j].total_points += discipline_athletes[discipline][i].points;
					country_athletes[j].country_athletes_count++;
				}
			}

			if (found_match == false)
			{
				strcpy_s(country_athletes[j].country, country);
				country_athletes[j].athletes[0] = discipline_athletes[discipline][i];
				country_athletes[j].total_points = discipline_athletes[discipline][i].points;
				country_athletes[j].country_athletes_count = 1;
				countries_count++;
			}
		}
	}

	//sort country arr by points
	for (i = 0; i < countries_count - 1; i++)
	{
		for (j = 0; j < countries_count - i - 1; j++)
		{
			if (country_athletes[j].total_points > country_athletes[j + 1].total_points)
			{
				CountryAthletes temp = country_athletes[j];
				country_athletes[j] = country_athletes[j + 1];
				country_athletes[j + 1] = temp;
			}
		}
	}

	// print the sorted country array
	for (i = 0; i < countries_count; i++)
	{
		cout << "Country: " << country_athletes[i].country << "; Total Points: " << country_athletes[i].total_points << endl;
		cout << "Athletes:" << endl;
		for (j = 0; j < country_athletes[i].country_athletes_count; j++)
		{
			cout << country_athletes[i].athletes[j].name << " - ";
			cout << country_athletes[i].athletes[j].points << endl;
		}
		cout << endl;
	}

	cout << "Press any key to continue.";
	_getch();
}

void athletes_queries(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count, CountryAthletes country_athletes[], int countries_count)
{
	char choice;

	do
	{
		system("cls");
		cout << "            ATHLETES QUERIES" << endl << endl;
		cout << "1 - Athletes by age" << endl;
		cout << "2 - Athletes by name" << endl;
		cout << "3 - Athlete with the most world_cup participations" << endl;
		cout << "4 - Country with the most athletes" << endl;
		cout << "B - Back" << endl;
		cout << endl;
		cout << "Your choice: ";

		choice = _getch();
		choice = toupper(choice); // convert to uppercase
		cout << choice;

		switch (choice)
		{
		case '1':
			athletes_by_age(discipline_athletes, athletes_count);
			break;
		case '2':
			athletes_by_name(discipline_athletes, athletes_count);
			break;
		case '3':
			max_olympic_participations(discipline_athletes, athletes_count);
			break;
		case '4':
			max_athletes_count(country_athletes, countries_count);
			break;
		case 'B':
			break;
		default:
			cout << endl << "Invalid choice. Press any key to continue." << endl;
			_getch();
		}

		cout << endl;

	} while (choice != 'B');
}

void athletes_by_age(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count)
{
	int i, j;
	Athlete athletes[ATHLETES_SIZE*DISCIPLINES_SIZE];
	int all_athletes_count = 0;;

	system("cls");
	cout << "Athletes by age:" << endl << endl;

	//copy athletes discipline_athletes to athletes arr
	for (i = 0; i < DISCIPLINES_SIZE; i++)
	{
		for (j = 0; j < athletes_count; j++)
		{
			athletes[all_athletes_count] = discipline_athletes[i][j];
			all_athletes_count++;
		}
	}

	//sort by age
	for (i = 0; i < all_athletes_count - 1; i++)
	{
		for (j = 0; j < all_athletes_count - i - 1; j++)
		{
			if (athletes[j].age > athletes[j + 1].age)
			{
				Athlete temp = athletes[j];
				athletes[j] = athletes[j + 1];
				athletes[j + 1] = temp;
			}
		}
	}

	//print sorted arr
	for (i = 0; i < all_athletes_count; i++)
	{
		cout << athletes[i].age << " " << athletes[i].name << endl;
	}

	cout << endl << "Press any key to continue.";
	_getch();
}

void athletes_by_name(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count)
{
	int i, j;
	Athlete athletes[ATHLETES_SIZE*DISCIPLINES_SIZE];
	int all_athletes_count = 0;

	system("cls");
	cout << "Athletes by name:" << endl << endl;

	//copy athletes discipline_athletes to athletes arr
	for (i = 0; i < DISCIPLINES_SIZE; i++)
	{
		for (j = 0; j < athletes_count; j++)
		{
			athletes[all_athletes_count] = discipline_athletes[i][j];
			all_athletes_count++;
		}
	}

	//sort by name
	for (i = 0; i < all_athletes_count - 1; i++)
	{
		for (j = 0; j < all_athletes_count - i - 1; j++)
		{
			if (strcmp(athletes[j].name, athletes[j + 1].name) > 0)
			{
				Athlete temp = athletes[j];
				athletes[j] = athletes[j + 1];
				athletes[j + 1] = temp;
			}
		}
	}

	//print athletes
	for (i = 0; i < all_athletes_count; i++)
	{
		cout << athletes[i].name << endl;
		cout << athletes[i].result << endl;
		cout << athletes[i].rank << endl;
		cout << athletes[i].points << endl;
	}

	cout << endl << "Press any key to continue.";
	_getch();
}

void max_olympic_participations(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count)
{
	int i, j;
	int all_athletes_count = 0;
	Athlete athlete_max_participations;

	system("cls");


	if (athletes_count == 0)
	{
		cout << "No athletes added!" << endl;
	}
	else
	{
		athlete_max_participations = discipline_athletes[0][0];

		for (i = 0; i < DISCIPLINES_SIZE; i++)
		{
			for (j = 0; j < athletes_count; j++)
			{
				if (discipline_athletes[i][j].world_cup_participations > athlete_max_participations.world_cup_participations)
				{
					athlete_max_participations = discipline_athletes[i][j];
				}
			}
		}

		cout << "Athlete with the most participations:" << endl << endl;
		cout << athlete_max_participations.name << " " << athlete_max_participations.world_cup_participations << endl;
	}

	cout << endl << "Press any key to continue.";
	_getch();
}

void max_athletes_count(CountryAthletes country_athletes[], int countries_count)
{
	int i, athletes_count;
	char country[20];

	system("cls");

	if (countries_count == 0) {
		cout << "No athletes added or medal table not printed!" << endl;
	}
	else {

		strcpy_s(country, country_athletes[0].country);
		athletes_count = country_athletes[0].country_athletes_count;

		for (i = 1; i < countries_count; i++)
		{
			if (country_athletes[i].country_athletes_count > athletes_count)
			{
				strcpy_s(country, country_athletes[i].country);
				athletes_count = country_athletes[i].country_athletes_count;
			}
		}

		cout << "Country with the most athletes:" << endl << endl;
		cout << country << " " << athletes_count << endl;
	}


	cout << endl << "Press any key to continue.";
	_getch();
}

void save_athletes(Athlete discipline_athletes[][ATHLETES_SIZE], int athletes_count)
{
	fstream fp;

	system("cls");

	fp.open("athlete.dat", ios::binary | ios::out);

	if (fp.fail())
	{
		cout << "Can't open file for writing!";
	}
	else
	{
		fp.write((char *)(&athletes_count), sizeof(int));
		fp.write((char *)discipline_athletes, sizeof(Athlete[DISCIPLINES_SIZE][ATHLETES_SIZE]));
		fp.close();
		cout << "File saved!";
	}

	cout << endl << endl << "Press any key to continue.";
	_getch();
}

void load_athletes(Athlete discipline_athletes[][ATHLETES_SIZE], int &athletes_count)
{
	fstream fp;

	system("cls");

	fp.open("athlete.dat", ios::binary | ios::in);

	if (fp.fail())
	{
		cout << "Can't open file for reading!";
	}
	else
	{
		fp.read((char *)(&athletes_count), sizeof(int));
		fp.read((char *)discipline_athletes, sizeof(Athlete[DISCIPLINES_SIZE][ATHLETES_SIZE]));
		fp.close();
		cout << "File loaded!";
	}

	cout << endl << endl << "Press any key to continue.";
	_getch();
}

