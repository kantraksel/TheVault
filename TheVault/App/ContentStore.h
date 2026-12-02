#pragma once
#include <vector>
#include <string>
#include <mutex>
#include "UnsavedState.h"
#include "Utils/SecureArray.h"

class ContentStore
{
private:
	std::vector<struct Pass> mStore;
	UnsavedState& unsavedState;
	std::recursive_mutex accessMutex;

	bool CheckBounds(int i);

public:
	static ContentStore& Get();

	ContentStore(UnsavedState& unsavedState);
	~ContentStore();
	void Reset();

	int GetCount();
	bool IsText(int i);
	bool IsFile(int i);

	int Add(const std::string_view& name);
	void Remove(int i);

	void SetName(int i, const std::string_view& name);
	std::string_view GetName(int i);

	void AddText(const std::string_view& name, const std::string_view& password);
	void SetText(int i, const std::string_view& password);
	std::string_view GetText(int i);

	bool AddFile(const std::string_view& name, const std::wstring_view& file);
	bool SetFile(int i, const std::wstring_view& file);
	bool ExtractFile(int i, const std::wstring_view& file);

	SecureArray Serialize();
	bool Deserialize(const SecureArray& data);

	auto& GetAccessLock()
	{
		return accessMutex;
	}
};
