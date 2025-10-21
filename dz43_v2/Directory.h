#pragma once
#include <iostream>
#include <string>
#include <fstream>

class Directory
{
	std::string companyName_, owner_, phoneNumber_, address_, companyType_;
public:
	Directory() = default;
	Directory(std::string companyName, std::string owner, std::string phoneNumber, std::string address, std::string compnayType)
		: companyName_{ companyName }
		, owner_{ owner }
		, phoneNumber_{ phoneNumber }
		, address_{ address }
		, companyType_{ compnayType }
	{
	}

	friend std::ostream& operator<<(std::ostream& os, const Directory& directory)
	{
		os << "\nCompany name: " << directory.companyName_ << " CEO: " << directory.owner_
			<< " Phone number: " << directory.phoneNumber_ << " Address: " << directory.address_ << " Type: " << directory.companyType_ << " / \n";

		return os;
	}


	void add(std::fstream& file)
	{
		file.clear();
		file.seekg(std::ios::beg);
		std::cout << "\nEnter company's name: ";
		std::getline(std::cin, companyName_);
		std::cout << "Enter owner of this company: ";
		std::getline(std::cin, owner_);
		std::cout << "Enter company's phone number: ";
		std::getline(std::cin, phoneNumber_);
		std::cout << "Enter company's address: ";
		std::getline(std::cin, address_);
		std::cout << "Enter company type: ";
		std::getline(std::cin, companyType_);
		Directory directryArr[1]
		{
			{companyName_, owner_, phoneNumber_, address_, companyType_}
		};
		for (int i{}; i < 1; ++i)
		{
			file << directryArr[i] << std::endl;
		}
	}

	void print(std::fstream& file)
	{
		std::string word{};
		std::string buff{};
		file.clear();
		file.seekg(std::ios::beg);
		while (!file.eof())
		{
			file >> buff;
			if (buff == "Company" || buff == "name:" || buff == "CEO:" || buff == "Phone" || buff == "number:" || buff == "Address:" || buff == "Type:" || buff == "/")
			{
				std::cout << word << std::endl;
				word = "";
			}

			if (buff != "Company" && buff != "name:" && buff != "CEO:" && buff != "Phone" && buff != "number:" && buff != "Address:" && buff != "Type:" && buff != "/")
			{
				word += buff;
				word += " ";
			}
		}
		std::cout << word << std::endl;
	}


	// Не вижу смысла писать отдельные функции для "Пошук за назвою", "Пошук за власником", 
	// "Пошук за номером телефону" или "Пошук за родом діяльності", поэтому решил написать одну универсальную функцию
	void find(std::fstream& file, std::string info)
	{
		std::string word{};
		std::string buff{};
		file.clear();
		file.seekg(std::ios::beg);
		while (!file.eof())
		{
			file >> buff;
			if (buff == "Company" || buff == "name:" || buff == "CEO:" || buff == "Phone" || buff == "number:" || buff == "Address:" || buff == "Type:" || buff == "/")
			{
				if (!word.empty()) word.pop_back();
				if (buff == "CEO:") companyName_ = word;
				if (buff == "Phone") owner_ = word;
				if (buff == "Address:") phoneNumber_ = word;
				if (buff == "Type:") address_ = word;
				if (buff == "/") companyType_ = word;
				if (word == info)
				{
					word = "";
					while (buff != "/" || !file.eof())
					{
						file >> buff;
						if (buff == "/" || file.eof())
						{
							file >> buff;
							if (buff != "/" && buff != " " && buff != "Company")
							{
								companyType_ = buff;
								break;
							}
							if (!word.empty())
							{
								companyType_ = word;
								break;
							}
						}
						else if (buff == "Company")
						{
							if (!companyType_.empty()) break;
							if (!word.empty())
							{
								companyType_ = word;
								break;
							}
							break;
						}
						if (buff == "Company" || buff == "name:" || buff == "CEO:" || buff == "Phone" || buff == "number:" || buff == "Address:" || buff == "Type:" || buff == "/")
						{
							if (!word.empty()) word.pop_back();
							if (buff == "CEO:") companyName_ = word;
							if (buff == "Phone") owner_ = word;
							if (buff == "Address:") phoneNumber_ = word;
							if (buff == "Type:") address_ = word;
							if (buff == "/") companyType_ = word;
							word = "";
						}
						if (buff != "Company" && buff != "name:" && buff != "CEO:" && buff != "Phone" && buff != "number:" && buff != "Address:" && buff != "Type:" && buff != "/")
						{
							word += buff;
							word += " ";
						}
					}
					std::cout << "Company name: " << companyName_ << " CEO: " << owner_ << " Phone number: " << phoneNumber_ << " Address: " << address_ << " Type: " << companyType_ << std::endl;
				}
				word = "";
			}
			if (buff != "Company" && buff != "name:" && buff != "CEO:" && buff != "Phone" && buff != "number:" && buff != "Address:" && buff != "Type:" && buff != "/")
			{
				word += buff;
				word += " ";
			}
		}
	}
};

