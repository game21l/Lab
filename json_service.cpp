#include "book.h"
#include "json.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <fstream>
using namespace std;
using json = nlohmann::json;
using nlohmann::json;
vector<Book> readJson(const string& filen) {
	vector<Book> books;
	ifstream file(filen);
	if (file.is_open())
	{
		json isonData;
		file >> isonData;
		file.close();
		for (const auto& item : isonData["books"]) {
			string title = item["title"];
			string author = item["author"];
			string genre = item["genre"];
			int year = item["year"];
			int pages = item["pages"];
			int price = item["price"];
			Book book;
			book.title = title;
			book.author = author;
			book.genre = genre;
			book.year = year;
			book.pages = pages;
			book.price = price;
			books.push_back(book);
		}
	}
	return books;
}

void writeJson(const string& filen, const vector<Book>& books) {

	json jsonArray = json::array();
	for (const auto& book : books) {
		json booksObject;
		booksObject["title"] = book.title;
		booksObject["author"] = book.author;
		booksObject["genre"] = book.genre;
		booksObject["year"] = book.year;
		booksObject["pages"] = book.pages;
		booksObject["price"] = book.price;
		jsonArray.push_back(booksObject);
	}
	ofstream file(filen);
	if (file.is_open()) return;
			file.close();
		
}

