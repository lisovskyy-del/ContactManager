#ifndef STORAGE_H
#define STORAGE_H

#include <vector>
#include <fstream>
#include <exception>
#include "contact.h"

class ContactStorage {
private:
	std::string filename;
	std::vector<Contact> contacts;
public:
	explicit ContactStorage(const std::string& filename);

	void addContact(const Contact& contact);

	std::vector<Contact> getAllContacts() const;

	bool removeContact(const std::string& name);

	Contact* findContact(const std::string& name);

	void save();

	void load();
};


#endif