#include "storage.h"
#include "contact.h"
#include <iostream>
#include <string>
#include <vector>

int main() {
	ContactStorage storage("contacts.json");
	storage.load();

	try {
		while (true) {
			int userChoice = -1;
			std::cout << "\n=== Contact Manager ===" <<
				"\n1. Add contact\n2. View all contacts\n3. Find contact\n4. Remove contact\n5. Exit\nChoose option: ";

			std::cin >> userChoice;
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			if (userChoice == 1) {
				std::string name;
				std::string phone;
				std::string email;
				std::cout << "\nEnter name: (ex: Ivan Petrenko): ";
				std::getline(std::cin, name);
				std::cout << "\nEnter phone: (ex: 555-444-333): ";
				std::getline(std::cin, phone);
				std::cout << "\nEnter email: (ex: ivan@example.com): ";
				std::getline(std::cin, email);

				Contact c(name, phone, email);
				storage.addContact(c);
				std::cout << "\nContact added succesfully!\n";
			}
			else if (userChoice == 2) {
				std::vector<Contact> contacts = storage.getAllContacts();
				if (contacts.empty()) {
					std::cout << "\nNo contacts found.\n";
				}
				else {
					std::cout << "\nAll contacts: \n";
					for (const auto& c : contacts) {
						std::cout << "Name: " << c.getName()
							<< ", Phone: " << c.getPhone()
							<< ", Email: " << c.getEmail() << "\n";
					}
				}
			}
			else if (userChoice == 3) {
				std::string name;
				std::cout << "\nEnter name to search: ";
				std::getline(std::cin, name);

				Contact const* c = storage.findContact(name);
				if (c) {
					std::cout << "\nFound contact: \n"
						<< "Name: " << c->getName()
						<< ", Phone: " << c->getPhone()
						<< ", Email: " << c->getEmail() << "\n";
				}
				else {
					std::cout << "\nContact not found.\n";
				}
			}
			else if (userChoice == 4) {
				std::string name;
				std::cout << "\nEnter name to remove: ";
				std::getline(std::cin, name);

				if (storage.removeContact(name)) {
					std::cout << "\nContact removed succesfully!\n";
				}
				else {
					std::cout << "\nContact not found.\n";
				}
			}
			else if (userChoice == 5) {
				std::cout << "\nExitting.\n";
				break;
			}
		}
	}
	catch (const std::runtime_error& e) {
		std::cerr << "Error: " << e.what() << std::endl;
	}

	return 0;
}