#pragma once
#include <unordered_map>
#include <string>
#include <format>
#include <functional>
#include "DogeDefines.h"
#include "DebugManager.h"

DOGE_NAMESPACE_BEGIN

template <typename T>
class ResourceBank
{
	bool attach_number_on_duplicate_key_automatically{ false };
	std::unordered_map<std::string, T*> deposit;
	std::function<void(T*)> custom_deleter{ nullptr };

public:
	ResourceBank(bool attach_number_on_duplicate_key_automatically, std::function<void(T*)> custom_deleter = nullptr);
	~ResourceBank();

	void Insert(std::string_view key, T* resource);
	T* Get(std::string_view key);
	void Delete(std::string_view key);
};

template<typename T>
inline ResourceBank<T>::ResourceBank(bool attach_number_on_duplicate_key_automatically, std::function<void(T*)> custom_deleter)
{
	this->attach_number_on_duplicate_key_automatically = attach_number_on_duplicate_key_automatically;
	deposit.reserve(24);

	this->custom_deleter = custom_deleter;
}

template<typename T>
inline ResourceBank<T>::~ResourceBank()
{
	if (custom_deleter == nullptr)
	{
		for (std::pair<std::string, T*> p : deposit)
		{
			delete p.second;
		}
	}
	else
	{
		for (std::pair<std::string, T*> p : deposit)
		{
			custom_deleter(p.second);
		}
	}
}

template<typename T>
inline void ResourceBank<T>::Insert(std::string_view _key, T* resource)
{
	std::string key(_key);
	if (deposit.find(key) != deposit.end())
	{
		if (attach_number_on_duplicate_key_automatically)
		{
			int number = 1;
			while (true)
			{
				std::string temp_key = std::format("{} ({})", key, number);
				if (deposit.find(key) == deposit.end())
				{
					key = temp_key;
					break;
				}
				else
				{
					++number;
				}
			}
		}
		else
		{
			Debug::LogError("Attempted to add resource via duplicate key.");
			return;
		}

		deposit[key] = resource;
	}
	else
	{
		deposit[key] = resource;
	}
}

template<typename T>
inline T* ResourceBank<T>::Get(std::string_view key)
{
	if (deposit.find(key.data()) == deposit.end())
	{
		Debug::LogError("Key does not exist.");
		return nullptr;
	}
	else
	{
		return deposit[key.data()];
	}
}

template<typename T>
inline void ResourceBank<T>::Delete(std::string_view key)
{
	if (deposit.find(key.data()) == deposit.end())
	{
		Debug::LogError("Attempted to delete resource via not exist key.");
		return;
	}
	else
	{
		delete deposit[key.data()];
		deposit.erase(key.data());
	}
}


DOGE_NAMESPACE_END

