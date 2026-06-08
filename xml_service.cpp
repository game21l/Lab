#include"book.h"
#include "pugixml.hpp"
#include <vector>
#include <string>
#include<iostream>

class ClassBook {
private:
    std::string title;
    std::string author;
    std::string genre;
    int year;
    int pages;
    int price;
public:
    ClassBook(string t, string a, string g, int y, int p, int pr)
    {
        title = t;
        author = a;
        genre = g;
        year = y;
        pages = p;
        price = pr;
    }

    void setTitle(const string& title) { this->title = title; }
    void setAuthor(const string& author) { this->author = author; }
    void setGenre(const string& genre) { this->genre = genre; }
    void setYear(int year) { this->year = year; }
    void setPages(int pages) { this->pages = pages; }
    void setPrice(int price) { this->price = price; }

    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    string getGenre() const { return genre; }
    int getYear() const { return year; }
    int getPages() const { return pages; }
    int getPrice() const { return price; }
};
std::vector<Book> readXML(const std::string& filename)
{
    std::vector<Book> books;

    pugi::xml_document doc;
    doc.load_file(filename.c_str());

    pugi::xml_node books_node = doc.child("books");

    for (pugi::xml_node book_node : books_node.children("book"))
    {
        std::string title = book_node.child("title").text().as_string();
        std::string author = book_node.child("author").text().as_string();
        std::string genre = book_node.child("genre").text().as_string();
        int year = book_node.child("year").text().as_int();
        int pages = book_node.child("pages").text().as_int();
        int price = book_node.child("price").text().as_int();
        Book book;
        book.title = title;
        book.author = author;
        book.genre = genre;
        book.year = year;
        book.pages = pages;
        book.price = price;
        books.push_back(book);
    }
    return books;
}
void writeBooksToXML(const std::string& filen, const std::vector<Book>& books)
{
    pugi::xml_document doc;
    pugi::xml_node books_node = doc.append_child("books");

    int id = 1;
    for (const auto& book : books)
    {
        ClassBook classs(book.title, book.author, book.genre, book.year, book.pages, book.price);
      
        pugi::xml_node book_node = books_node.append_child("book");

        book_node.append_attribute("id") = id++;
        book_node.append_attribute("available") = "yes";

        pugi::xml_node title_node = book_node.append_child("title");
        title_node.text().set(classs.getTitle().c_str());

        pugi::xml_node author_node = book_node.append_child("author");
        author_node.text().set(classs.getAuthor().c_str());

        pugi::xml_node genre_node = book_node.append_child("genre");
        genre_node.text().set(classs.getGenre().c_str());

        pugi::xml_node year_node = book_node.append_child("year");
        year_node.text().set(classs.getYear());

        pugi::xml_node pages_node = book_node.append_child("pages");
        pages_node.text().set(classs.getPages());

        pugi::xml_node price_node = book_node.append_child("price");
        price_node.text().set(classs.getPrice());
        price_node.append_attribute("currency") = "RUB";
    }

    doc.save_file(filen.c_str(), "  ");

}