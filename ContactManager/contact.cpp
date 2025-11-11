#include "contact.h"

void Contact::to_json(nlohmann::json& j, const Contact& c) {
	j = nlohmann::json{
		{ "name", c.name },
		{ "phone", c.phone },
		{ "email", c.email }
	};
}

void Contact::from_json(const nlohmann::json& j, Contact& c) {
	j.at("name").get_to(c.name);
	j.at("phone").get_to(c.phone);
	j.at("email").get_to(c.email);
}

Contact::Contact(std::string const& name, std::string const& phone, std::string const& email) :
	name(name), phone(phone), email(email)
{
}

const std::string& Contact::getName() const {
	return name;
}

const std::string& Contact::getPhone() const {
	return phone;
}

const std::string& Contact::getEmail() const {
	return email;
}

void Contact::setName(const std::string& userName) {
	name = userName;
}

void Contact::setPhone(const std::string& userPhone) {
	phone = userPhone;
}

void Contact::setEmail(const std::string& userEmail) {
	email = userEmail;
}

nlohmann::json Contact::toJson() const {
	nlohmann::json j;
	this->to_json(j, *this);
	return j;
}

void Contact::fromJson(const nlohmann::json& j) {
	this->from_json(j, *this);
}
