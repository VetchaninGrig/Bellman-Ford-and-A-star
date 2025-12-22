#include<iostream>
#include<climits>
#include<vector>
#include <queue>
#include<chrono>
#include<sstream>
#include <iomanip>
#include<random>
#include<set>
using namespace std;

vector<vector<pair<int, int>>> create_graph()//ввод списков смежности графа через клавиатуру
{
	int n, i, r, v;
	cout << "Введите количество вершин: ";
	while (!(cin >> n) or n < 1)
	{
		cout << "Ошибка! Введите положительное число: ";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	vector<vector<pair<int, int>>> graph(n);
	cout << "\nВведите смежные вершины и расстояния:\n";
	cout << "Формат: для каждой вершины вводите пары чисел через пробел.\n";
	cout << "Пример: для вершины 1: 2 5 3 10 - означает ребро 1->2 вес = 5, 1->3 вес = 10.\n";
	cout << "Если у вершины нет смежных вершин, введите 0 0.\n\n";
	for (i = 0; i < n;i++)
	{
		cout << "Вершина " << i + 1 << ": ";
		do {
			cin >> v >> r;
			if (v != 0 or r != 0)
			{
				if (v<1 or v>n)
				{
					cout << "Ошибка! Вершины " << v << " не существует. Некорректные данные не сохранены.\n";
				}
				else graph[i].push_back({ v - 1,r });
			}
		} while (cin.get() != '\n');
	}
	cout << "\n";
	return graph;
}

void vis_graph(vector<vector<pair<int, int>>>& graph)//вывод списков смежности на экран
{
	for (int i = 0;i < graph.size();i++)
	{
		cout << "Вершина " << i + 1 << ": ";
		for (const auto v : graph[i])
		{
			if (v.second < 0) cout << v.first + 1 << "-(" << v.second << ")  ";
			else cout << v.first + 1 << "-" << v.second << "  ";
		}
		cout << "\n";
	}
	cout << "\n";
}

vector<int> Bellman_Ford(vector<vector<pair<int, int>>>& graph, int start)//алгоритм Беллмана-Форда
{


	bool negative = 0;
	int i, k, n = graph.size();
	vector<int> dist(n, INT_MAX);
	if (start > n or start < 1)
	{
		cout << "Вершины " << start << " не существует. В качестве начальной вершины будет использована вершина 1.\n";
		start = 0;
	}
	else start -= 1;
	dist[start] = 0;
	for (k = 0;k < n - 1;k++)//релаксация ребер n-1 раз
	{
		for (i = 0;i < n;i++)
		{
			if (dist[i] != INT_MAX)
			{
				for (const auto v : graph[i])
				{
					dist[v.first] = min(dist[v.first], dist[i] + v.second);
				}
			}
		}
	}
	i = 0;
	while (!negative and i < n)//проверка на отрицательный цикл
	{
		if (dist[i] != INT_MAX)
		{
			for (const auto v : graph[i])
			{
				if (dist[v.first] > dist[i] + v.second) negative = true;
			}
		}
		i++;
	}
	if (negative)cout << "В графе есть цикл отрицательного веса.\n";
	return dist;
}

void vis_dist(vector<int>& dist)//вывод результата алогритма Беллмана-Форда
{
	int n = dist.size(), s = 0, i = 0;
	for (int e : dist)
	{
		if (e != INT_MAX) i = max(abs(i), abs(e));
		else i = max(abs(i), 4);
	}
	while (i > 0)
	{
		i /= 10;
		s++;
	}
	s += 1;
	cout << "   Вершина | ";
	for (i = 0;i < n;i++)cout << setw(s) << i + 1 << "|";
	cout << "\n" << string(n * (s + 1) + 13, '-') << "\nРасстояние | ";
	for (i = 0;i < n;i++)
	{
		if (dist[i] == INT_MAX)cout << setw(s + 1) << "inf|";
		else cout << setw(s) << dist[i] << "|";
	}
	cout << "\n";
}

vector<int> heuristic(vector<vector<pair<int, int>>>& graph, int vertex)//оценка эвристики (минимальный вес ребра в графе * количество ребер до вершины vertex)
{
	int m = INT_MAX, i, n = graph.size();
	vector<int> h(n, INT_MAX);
	vector<bool> visited(n, false);
	queue<int> q;
	if (vertex > n or vertex < 1)
	{
		cout << "Вершины " << vertex << " не существует. Эвристика будет расчитана для вершины " << n << "\n";
		vertex = n - 1;
	}
	else vertex -= 1;
	q.push(vertex);
	visited[vertex] = true;
	h[vertex] = 0;
	for (i = 0;i < n;i++)
	{
		for (auto v : graph[i])
		{
			m = min(m, v.second);
		}
	}
	while (!q.empty())
	{
		n = q.front();
		q.pop();
		for (auto v : graph[n])
		{
			if (!visited[v.first])
			{
				visited[v.first] = true;
				q.push(v.first);
				h[v.first] = (h[n] + 1) * m;
			}
		}
	}
	return h;
}

int A_star(vector<vector<pair<int, int>>>& graph, vector<int>& h, int start, int end, vector<int>& way)//алгоритм A-star
{

	int n = graph.size(), vertex, new_g;
	vector<int> g(n, INT_MAX), from(n);
	vector<bool> visited(n, false);
	start -= 1;
	end -= 1;
	if (end > n - 1 or end < 0)
	{
		cout << "Вершины " << end + 1 << " не существует. В качестве конечной вершины будет использована вершина " << n << ".\n";
		end = n - 1;
	}
	if (start > n - 1 or start < 0)
	{
		cout << "Вершины " << start + 1 << " не существует. В качестве начальной вершины использована взята вершина 1.\n";
		start = 0;
	}
	g[start] = 0;
	auto comparator = [&h, &g](int vertex1, int vertex2) ->bool
		{
			return h[vertex1] + g[vertex1] > h[vertex2] + g[vertex2];
		};
	priority_queue<int, vector<int>, decltype(comparator)> pq(comparator);
	pq.push(start);
	while (!pq.empty())
	{
		vertex = pq.top();
		pq.pop();
		if (vertex == end)
		{
			way.clear();
			way.push_back(end);
			while (vertex != start)
			{
				vertex = from[vertex];
				way.push_back(vertex);
			}
			return g[end];
		}
		if (!visited[vertex] and g[vertex] != INT_MAX)
		{
			for (const auto v : graph[vertex])
			{
				new_g = g[vertex] + v.second;
				if (new_g < g[v.first])
				{
					from[v.first] = vertex;
					g[v.first] = new_g;
					pq.push(v.first);
				}
			}
		}
		visited[vertex] = true;
	}
	cout << "Не существует пути из вершины " << start + 1 << " в вершину " << end + 1 << ".\n";
	return INT_MAX;
}

void vis_way(vector<int>& way)//вывод пути, найденного алгоритмом A-star
{
	if (!way.empty())
	{
		cout << "Кратчайший маршрут из вершины " << way[way.size() - 1] + 1 << " в врешину " << way[0] + 1 << ":\n" << way[way.size() - 1] + 1;
		for (int i = way.size() - 2;i >= 0;i--)cout << "->" << way[i] + 1;
		cout << "\n";
	}
}

vector<vector<pair<int, int>>> rand_graph(int vertex, int edges)//создание случайного графа
{
	random_device rd;
	mt19937 gen(rd());
	vector<vector<pair<int, int>>> graph(vertex);
	set<pair<int, int>> exist;
	int i, r1 = 0, r2 = 0, weight, j = 0;
	vector<int> vect(vertex - 1);
	for (i = 0;i < vertex - 1;i++)vect[i] = i + 1;
	uniform_int_distribution<> w(1, 20);
	i = vertex - 2;
	while (i >= 0 and edges > 0)
	{
		if (i != 0)
		{
			uniform_int_distribution<> vert(0, i - 1);
			j = vert(gen);
		}
		else j = 0;
		r2 = vect[j];
		weight = w(gen);
		graph[r1].push_back({ r2,weight });
		exist.insert({ r1,r2 });
		if (edges != 1)
		{
			graph[r2].push_back({ r1,weight });
			exist.insert({ r2,r1 });
			swap(vect[j], vect[i]);
			r1 = r2;
		}
		edges -= 2;
		i--;
	}
	uniform_int_distribution<> edg(0, vertex - 1);
	while (edges > 0)
	{
		i = edg(gen);
		j = edg(gen);
		weight = w(gen);
		if (i != j and exist.find({ i,j }) == exist.end())
		{
			graph[i].push_back({ j,weight });
			exist.insert({ i,j });
			edges--;
		}
	}
	return graph;
}

void one_graph(vector<int>& dist, vector<int>& way, int& d)//Тест алгоритма на графе, введенном с клавиатуры
{
	dist.clear();
	way.clear();
	cout << "\n=== Режим 1. Демонстрация алгоритмов в конкретном графе ===\n";
	vector<vector<pair<int, int>>> graph;
	vector <int> h;
	int vertex1, vertex2;//начальная и конечная вершина
	cout << "Выберите способ создания графа:\n1. Ввод графа с клавиатуры;\n2. Создание случайного графа.\n";
	while (!(cin >> vertex1) or vertex1 < 1 or vertex1>2)
	{
		cout << "Ошибка! Введите корректные данные:\n";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	if (vertex1 == 1)graph = create_graph();//считывание графа с клавиатуры
	else
	{
		int QVert, QEdg;
		cout << "Введите количество вершин: ";
		while (!(cin >> QVert) or QVert < 1)
		{
			cout << "Ошибка! Введите положительное число: ";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		cout << "Введите количество ребер. Введите число от 1 до " << QVert * (QVert - 1) << ": ";
		while (!(cin >> QEdg) or QEdg < 1 or QEdg>QVert * (QVert - 1))
		{
			cout << "Ошибка! Введите корректные данные: ";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		graph = rand_graph(QVert, QEdg);//Создание случайного графа
	}
	cout << "Введите начальную и конечную вершину графа через пробел:\n";
	while (!(cin >> vertex1 >> vertex2) or vertex1<1 or vertex2<1 or vertex1>graph.size() or vertex2>graph.size())
	{
		cout << "Ошибка! Введена несуществующая вершина. Введите корректные данные:\n";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	cout << "Заданный граф:\n";
	vis_graph(graph);//вывод графа на экран
	dist = Bellman_Ford(graph, vertex1);//вычисление расстояний методом Беллмана-Форда
	cout << "Кратчайшие расстояния от вершины " << vertex1 << " до других вершин (Метод Беллмана - Форда): \n";
	vis_dist(dist);//вывод расстояний
	cout << "\nМетод A-star:\n";
	h = heuristic(graph, vertex2);//вычисление эвристики
	d = A_star(graph, h, vertex1, vertex2, way);//вычисление расстояния методом A-star
	vis_way(way);
	cout << "Длина маршрута: ";
	if (d != INT_MAX)cout << d;
	else cout << "inf";
	cout << "\n=== Тестирование окончено ===\n\n";
}

void time_test()//Время  выполнения алгоритмов
{
	cout << "\n=== Режим 2. Замеры производительности на случайных графах ===\n";
	random_device rd;
	mt19937 gen(rd());
	bool type = false;
	int edges, a, b, v1, v2, k, i, ktest;
	vector<int> d, w, gr_sizes;
	vector<vector<pair<int, int>>> graph;
	cout << "Выберите тип графа\n1. Плотный;\n2. Разреженный.\n";
	while (!(cin >> i) or i < 1 or i > 2)
	{
		cout << "Ошибка! Введите корректные данные:\n";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	if (i == 1)type = true;
	cout << "Введите количество тестов (рекомендуется не более 1000):\n";
	cin >> ktest;
	cout << "Через пробел введите размеры графов для тестирования (рекомендуется не более ";
	if (type)cout << "500).";
	else cout << "2000).";
	cout << " Для окончания ввода введите 0.\n";
	do {
		cin >> i;
		if (i > 0) gr_sizes.push_back(i);
	} while (i != 0);
	auto start = chrono::high_resolution_clock::now();
	auto end = chrono::high_resolution_clock::now();
	auto dur1 = chrono::microseconds(0);
	auto dur2 = chrono::microseconds(0);
	for (int vertex : gr_sizes)
	{
		cout << "Выполнение расчетов...\n";
		dur1 = chrono::microseconds(0);
		dur2 = chrono::microseconds(0);
		if (type)
		{
			a = vertex * (vertex - 1) / 4 * 3;
			b = vertex * (vertex - 1);
		}
		else
		{
			a = (vertex - 1) * 2;
			b = vertex * (vertex - 1) / 4;
		}
		if (a == 0)a = 1;
		if (b == 0)b = 1;
		if (a > b) swap(a, b);
		uniform_int_distribution<> edg(a, b);
		uniform_int_distribution<> vert(1, vertex);
		for (i = 0;i < ktest;i++)
		{
			edges = edg(gen);
			graph = rand_graph(vertex, edges);
			v1 = vert(gen);
			v2 = vert(gen);
			start = chrono::high_resolution_clock::now();
			d = Bellman_Ford(graph, v2);
			end = chrono::high_resolution_clock::now();
			dur1 += chrono::duration_cast<chrono::microseconds>(end - start);
			d.clear();
			d = heuristic(graph, v2);
			start = chrono::high_resolution_clock::now();
			k = A_star(graph, d, v1, v2, w);
			end = chrono::high_resolution_clock::now();
			dur2 += chrono::duration_cast<chrono::microseconds>(end - start);
			d.clear();
		}
		cout << "\nРазмер массива:" << vertex << "\n";
		cout << "Алгоритм Беллмана-Форда: " << dur1.count() << " мкс (" << dur1.count() / 1000000. << " с)\n";
		cout << "Алгоритм A-star: " << dur2.count() << " мкс (" << dur2.count() / 1000000. << " с)\n";
		cout << "Общее время: " << (dur1 + dur2).count() << " мкс (" << (dur1 + dur2).count() / 1000000. << " с)\n\n";
	}
	cout << "=== Замеры производительности окончены ===\n\n";
}

int main()
{
	setlocale(LC_CTYPE, "rus");
	srand((unsigned int)time(NULL));
	vector <int> dist, way;
	int d, move;
	cout << "=== Демонстрация работы алгоритмов Беллмана-Форда и A-star ===\n";
	do {
		cout << "Выберите режим:\n";
		cout << "1. Демонстрация алгоритмов на примере конкретного графа;\n";
		cout << "2. Замеры производительности на случайных графах;\n";
		cout << "3. Выход.\n";
		while (!(cin >> move) or move < 1 or move>3)
		{
			cout << "Такого варианта нет. Введите корректные данные: ";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		if (move == 1)one_graph(dist, way, d);
		else if (move == 2) time_test();
	} while (move != 3);
	cout << "Программа завершила работу.\n";
	system("pause>nul");
	return 0;
}


/*
Примеры для ввода с клавиатуры:
3
2 7 3 11
1 7 3 3
1 11 2 3
1 3



6
2 3 3 5
1 3 4 2 5 7
1 5 4 4 6 8
2 2 3 4 5 3 6 1
2 7 4 3
3 8 4 1
2 5
*/