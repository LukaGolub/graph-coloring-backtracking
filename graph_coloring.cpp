#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// Moze li se vrh obojit
bool provjera(int v, const vector<vector<int>> &graf, vector<int> &boje, int c)
{
   for (int i = 0; i < graf.size(); i++)
   {
      if (graf[v][i] == 1 && boje[i] == c)
      {
         return false; // Susjedni vrh već ima istu boju
      }
   }
   return true;
}

// Bojanje
bool bojanje(const vector<vector<int>> &graf, int m, vector<int> &boje, int v)
{
   if (v == graf.size())
   {
      return true; // Svi vrhovi su obojeni
   }

   for (int c = 1; c <= m; c++)
   {
      if (provjera(v, graf, boje, c))
      {
         boje[v] = c;
         if (bojanje(graf, m, boje, v + 1))
         {
            return true;
         }
         boje[v] = 0;
      }
   }

   return false; // Nema rješenja
}

bool bojanjeGrafa(const vector<vector<int>> &graf, int m)
{
   vector<int> boje(graf.size(), 0);
   return bojanje(graf, m, boje, 0);
}

int main()
{
   string datoteka;
   cout << "Unesite ime datoteke: ";
   cin >> datoteka;

   ifstream inputFile(datoteka);
   if (!inputFile)
   {
      cout << "Neispravna datoteka" << endl;
      return 1;
   }

   int n, k;
   inputFile >> n >> k;

   vector<vector<int>> graf(n, vector<int>(n));
   for (int i = 0; i < n; i++)
   {
      string line;
      inputFile >> line;
      for (int j = 0; j < n; j++)
      {
         graf[i][j] = line[j] - '0'; // Pretvori znak u broj
      }
   }

   inputFile.close();

   if (bojanjeGrafa(graf, k))
   {
      cout << "Rjesenje: 1" << endl;
   }
   else
   {
      cout << "Rjesenje: 0" << endl;
   }

   return 0;
}
