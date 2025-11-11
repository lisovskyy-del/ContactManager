#ifndef CONTACT_H
#define CONTACT_H

#include <iostream>
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class Contact {
private:
	std::string name;
	std::string phone;
	std::string email;

	static void to_json(nlohmann::json& j, const Contact& c);

	static void from_json(const nlohmann::json& j, Contact& c);
public:
	Contact() = default;
	Contact(std::string const& name, std::string const& phone, std::string const& email);

	const std::string& getName() const;

	const std::string& getPhone() const;

	const std::string& getEmail() const;

	void setName(const std::string& userName);

	void setPhone(const std::string& userPhone);

	void setEmail(const std::string& userEmail);

	nlohmann::json toJson() const;

	void fromJson(const nlohmann::json& j);
};

#endif