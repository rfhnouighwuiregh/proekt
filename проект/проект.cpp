#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <algorithm>
#include <locale>

using namespace std;

// Функция для приведения строки к нижнему регистру и удаления пробелов
string toLowerTrim(const string& s) {
    string res = s;
    transform(res.begin(), res.end(), res.begin(), ::tolower);
    res.erase(remove_if(res.begin(), res.end(), ::isspace), res.end());
    return res;
}

int main() {
    setlocale(LC_ALL, "Russian");
    // Маппинг названий станций на их ID
    unordered_map<string, int> stationId;
    vector<string> stationName; // Список названий станций
    vector<vector<int>> adj(400); // Список смежности для графа (примерно 400 станций)

    // Функция для получения ID станции, создание новой при необходимости
    auto getId = [&](const string& s) {
        string key = toLowerTrim(s);
        if (stationId.count(key) == 0) {
            int id = stationName.size();
            stationId[key] = id;
            stationName.push_back(s);
            adj.resize(stationName.size() + 10); // Резервируем место
        }
        return stationId[key];
        };

    // Данные о линиях метро (как в исходном коде)
    vector<vector<string>> lines = {
        // Линия 1: Сокольническая
        {"Bulvar Rokossovskogo", "Cherkizovskaya", "Preobrazhenskaya Ploshchad", "Sokolniki", "Krasnoselskaya", "Komsomolskaya", "Krasnye Vorota", "Chistye Prudy", "Lubyanka", "Okhotny Ryad", "Biblioteka Imeni Lenina", "Kropotkinskaya", "Park Kultury", "Frunzenskaya", "Sportivnaya", "Vorobyovy Gory", "Universitet", "Prospekt Vernadskogo", "Yugo-Zapadnaya", "Troparyovo", "Rumyantsevo", "Salaryevo", "Filatov Lug", "Prokshino", "Olkhovaya", "Novomoskovskaya", "Potapovo"},
        // Линия 2: Замоскворецкая
        {"Khovrino", "Belomorskaya", "Rechnoy Vokzal", "Vodny Stadion", "Voykovskaya", "Sokol", "Aeroport", "Dinamo", "Belorusskaya", "Mayakovskaya", "Tverskaya", "Teatralnaya", "Novokuznetskaya", "Paveletskaya", "Avtozavodskaya", "Tekhnopark", "Kolomenskaya", "Kashirskaya", "Kantemirovskaya", "Tsaritsyno", "Orekhovo", "Domodedovskaya", "Krasnogvardeyskaya", "Alma-Atinskaya"},
        // Линия 3: Арбатско-Покровская
        {"Pyatnitskoye Shosse", "Mitino", "Volokolamskaya", "Myakinino", "Strogino", "Krylatskoye", "Molodyozhnaya", "Kuntsevskaya", "Slavyansky Bulvar", "Park Pobedy", "Kiyevskaya", "Smolenskaya", "Arbatskaya", "Ploshchad Revolyutsii", "Kurskaya", "Baumanskaya", "Elektrozavodskaya", "Semyonovskaya", "Partizanskaya", "Izmaylovskaya", "Pervomayskaya", "Shchyolkovskaya"},
        // Линия 4: Филёвская
        {"Kuntsevskaya", "Pionerskaya", "Filyovsky Park", "Bagrationovskaya", "Fili", "Kutuzovskaya", "Studencheskaya", "Moskva-City", "Delovoy Tsentr", "Kiyevskaya", "Smolenskaya", "Arbatskaya", "Aleksandrovsky Sad"},
        // Линия 5: Кольцевая
        {"Kiyevskaya", "Krasnopresnenskaya", "Belorusskaya", "Novoslobodskaya", "Prospekt Mira", "Komsomolskaya", "Kurskaya", "Taganskaya", "Paveletskaya", "Dobryninskaya", "Oktyabrskaya", "Park Kultury"},
        // Линия 6: Калужско-Рижская
        {"Medvedkovo", "Babushkinskaya", "Sviblovo", "Botanichesky Sad", "VDNKh", "Alekseyevskaya", "Rizhskaya", "Prospekt Mira", "Sukharevskaya", "Turgenevskaya", "Kitay-gorod", "Tretyakovskaya", "Oktyabrskaya", "Shabolovskaya", "Leninsky Prospekt", "Akademicheskaya", "Profsoyuznaya", "Novye Cheryomushki", "Kaluzhskaya", "Belyayevo", "Konkovo", "Tyoply Stan", "Yasenevo", "Novoyasenevskaya"},
        // Линия 7: Таганско-Краснопресненская
        {"Planernaya", "Skhodnenskaya", "Tushinskaya", "Spartak", "Shchukinskaya", "Oktyabrskoye Pole", "Polezhayevskaya", "Begovaya", "Ulitsa 1905 Goda", "Barrikadnaya", "Pushkinskaya", "Kuznetsky Most", "Kitay-gorod", "Taganskaya", "Proletarskaya", "Volgogradsky Prospekt", "Tekstilshchiki", "Kuzminki", "Ryazansky Prospekt", "Vykhino", "Lermontovsky Prospekt", "Zhulebino", "Kotelniki"},
        // Линия 8 Восток: Калининская
        {"Tretyakovskaya", "Marksistskaya", "Ploshchad Ilyicha", "Aviamotornaya", "Shosse Entuziastov", "Perovo", "Novogireyevo", "Novokosino"},
        // Линия 8 Запад: Солнцевская
        {"Rasskazovka", "Novoperedelkino", "Borovskoye Shosse", "Solntsevo", "Govorovo", "Ozyornaya", "Michurinsky Prospekt", "Ramenki", "Lomonosovsky Prospekt", "Minskaya", "Park Pobedy", "Delovoy Tsentr", "Aeroport Vnukovo", "Pykhtino"},
        // Линия 9: Серпуховско-Тимирязевская
        {"Altufyevo", "Bibirevo", "Otradnoye", "Vladykino", "Petrovsko-Razumovskaya", "Timiryazevskaya", "Dmitrovskaya", "Savyolovskaya", "Mendeleyevskaya", "Tsvetnoy Bulvar", "Chekhovskaya", "Borovitskaya", "Polyanka", "Serpukhovskaya", "Tulskaya", "Nagatinskaya", "Nagornaya", "Nakhimovsky Prospekt", "Sevastopolskaya", "Chertanovskaya", "Yuzhnaya", "Prazhskaya", "Ulitsa Akademika Yangelya", "Annino", "Bulvar Dmitriya Donskogo"},
        // Линия 10: Люблинско-Дмитровская
        {"Fiztekh", "Lianozovo", "Yakhromskaya", "Seligerskaya", "Verkhnie Likhobory", "Okruzhnaya", "Petrovsko-Razumovskaya", "Fonvizinskaya", "Butyrskaya", "Maryina Roshcha", "Dostoyevskaya", "Trubnaya", "Sretensky Bulvar", "Chkalovskaya", "Rimskaya", "Krestyanskaya Zastava", "Dubrovka", "Kozhukhovskaya", "Pechatniki", "Volzhskaya", "Lyublino", "Bratislavskaya", "Maryino", "Borisovo", "Shipilovskaya", "Zyablikovo"},
        // Линия 11: Большая Кольцевая
        {"Maryina Roshcha", "Rizhskaya", "Sokolniki", "Elektrozavodskaya", "Lefortovo", "Aviamotornaya", "Nizhegorodskaya", "Tekstilshchiki", "Pechatniki", "Nagatinsky Zaton", "Klenovy Bulvar", "Kashirskaya", "Varshavskaya", "Kakhovskaya", "Zyuzino", "Vorontsovskaya", "Novatorskaya", "Prospekt Vernadskogo", "Michurinsky Prospekt", "Aminyevskaya", "Davydkovo", "Kuntsevskaya", "Terekhovo", "Mnyovniki", "Narodnoye Opolcheniye", "Khoroshyovskaya", "CSKA", "Petrovsky Park", "Savyolovskaya"},
        // Линия 12: Бутовская
        {"Bittsevsky Park", "Lesoparkovaya", "Ulitsa Starokachalovskaya"},
        // Линия 15: Некрасовская
        {"Nizhegorodskaya", "Pechatniki", "Tekstilshchiki", "Volzhskaya", "Lyublino", "Maryino", "Borisovo", "Shipilovskaya", "Zyablikovo"},
        // Линия 16: Троицкая
        {"Novatorskaya", "Prospekt Vernadskogo", "Michurinsky Prospekt", "Aminyevskaya", "Davydkovo", "Kuntsevskaya", "Terekhovo", "Mnyovniki", "Narodnoye Opolcheniye", "Khoroshyovskaya", "CSKA", "Petrovsky Park", "Savyolovskaya", "Dmitrovskaya", "Butyrskaya", "Maryina Roshcha", "Rizhskaya", "Sokolniki", "Lefortovo", "Aviamotornaya", "Nizhegorodskaya", "Nagatinsky Zaton", "Klenovy Bulvar", "Kashirskaya", "Varshavskaya", "Kakhovskaya", "Zyuzino", "Vorontsovskaya"}
    };

    // Построение графа: связи между станциями
    for (auto& line : lines) {
        for (size_t i = 0; i < line.size() - 1; ++i) {
            int a = getId(line[i]);
            int b = getId(line[i + 1]);
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
    }

    // Закрытие кольцевых линий
    int first5 = getId("Kiyevskaya");
    int last5 = getId("Park Kultury");
    adj[first5].push_back(last5);
    adj[last5].push_back(first5);

    int first11 = getId("Maryina Roshcha");
    int last11 = getId("Savyolovskaya");
    adj[first11].push_back(last11);
    adj[last11].push_back(first11);

    // Ввод начальной и конечной станций
    string start, end;
    cout << "Введите начальную станцию (на английском, например, Sokolniki): ";
    getline(cin, start);
    start = toLowerTrim(start);
    cout << "Введите конечную станцию (на английском, например, Kiyevskaya): ";
    getline(cin, end);
    end = toLowerTrim(end);

    // Проверка существования станций
    if (stationId.count(start) == 0 || stationId.count(end) == 0) {
        cout << "Одна или обе станции не найдены. Доступные станции:" << endl;
        for (const auto& name : stationName) {
            cout << name << endl;
        }
        return 1;
    }

    // Проверка на одинаковые станции
    if (start == end) {
        cout << "Начальная и конечная станции совпадают: " << stationName[stationId[start]] << endl;
        return 0;
    }

    // Алгоритм BFS для поиска кратчайшего маршрута
    auto findPath = [&](const string& start, const string& end) -> vector<string> {
        int s = stationId[start];
        int e = stationId[end];
        vector<int> parent(stationName.size(), -1);
        vector<bool> visited(stationName.size(), false);
        queue<int> q;
        q.push(s);
        visited[s] = true;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (u == e) break;
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    parent[v] = u;
                    q.push(v);
                }
            }
        }
        if (!visited[e]) {
            return { "Маршрут не найден" };
        }
        vector<string> path;
        for (int at = e; at != -1; at = parent[at]) {
            path.push_back(stationName[at]);
        }
        reverse(path.begin(), path.end());
        return path;
        };

    // Вывод маршрута
    vector<string> path = findPath(start, end);
    cout << "Оптимальный маршрут (по количеству станций):" << endl;
    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i];
        if (i < path.size() - 1) cout << " -> ";
    }
    cout << endl;

    return 0;
}