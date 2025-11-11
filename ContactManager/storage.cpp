#include "storage.h"

ContactStorage::ContactStorage(const std::string& filename) :
	filename(filename)
{
	load();
}

void ContactStorage::addContact(const Contact& contact) {
	contacts.push_back(contact);

	save();
}

std::vector<Contact> ContactStorage::getAllContacts() const {
	return contacts;
}

bool ContactStorage::removeContact(const std::string& name) {
	for (auto it = contacts.begin(); it != contacts.end(); ++it) {
		if (it->getName() == name) {
			contacts.erase(it);
			save();
			return true;
		}
	}

	return false;
}

Contact* ContactStorage::findContact(const std::string& name) {
	for (auto it = contacts.begin(); it != contacts.end(); ++it) {
		if (it->getName() == name) {
			return &(*it);
		}
	}

	return nullptr;
}

void ContactStorage::save() {
	nlohmann::json j = nlohmann::json::array();

	for (const auto& c : contacts) {
		j.push_back(c.toJson());
	}

	std::ofstream outFile(filename);
	if (!outFile.is_open()) {
		throw std::runtime_error("Failed to open file for writing.");
	}
	outFile << j.dump(4);
}

void ContactStorage::load() {
	std::ifstream f(filename);

	if (!f.is_open() || f.peek() == std::ifstream::traits_type::eof()) { // check if failed to open OR opened but empty
		contacts.clear();
		return;
	}

	nlohmann::json j;
	f >> j;

	contacts.clear();
	for (const auto& jc : j) {
		Contact c;

		if (!jc.contains("name") || jc["name"].get<std::string>().empty()) {
			throw std::runtime_error("Invalid or missing 'name' field in JSON.");
		}

		if (!jc.contains("phone") || jc["phone"].get<std::string>().empty()) {
			throw std::runtime_error("Invalid or missing 'phone' field in JSON.");
		}

		std::string email = jc.contains("email") ? jc["email"].get<std::string>() : "";
		if (email.empty() || email.find("@") == std::string::npos) {
			throw std::runtime_error("Invalid or missing 'email' field in JSON.");
		}

		c.fromJson(jc);
		contacts.push_back(c);
	}
}