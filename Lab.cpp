#include "book.h"
#include "json_service.h"
#include <iostream>
#include <vector>

using namespace std;
int main()
{
	string file = "books.json";
	vector<Book> books = readJson(file);
	cout << "Buy";
	cout << "hello world";
	return 0;
}
