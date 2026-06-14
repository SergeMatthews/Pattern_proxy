#include <iostream>
#include <string>
#include <map>

class VeryHeavyDataBase
{
public:
    std::string GetData(const std::string& key) const noexcept
    {
        return "Very Big Data String: " + key;
    }
};

class TestDB : public VeryHeavyDataBase
{
public:
    explicit TestDB(VeryHeavyDataBase* real_object) : real_db_(real_object) {}
    std::string GetData(const std::string& key) noexcept
    {
        return "test_data\n";
    }
private:
    VeryHeavyDataBase* real_db_;
};

class CacheProxyDB : public VeryHeavyDataBase
{
public:
    explicit CacheProxyDB(VeryHeavyDataBase* real_object) : real_db_(real_object) {}
    std::string GetData(const std::string& key) noexcept
    {
        if (cache_.find(key) == cache_.end())
        {
            std::cout << "Get from real object\n";
            cache_[key] = real_db_->GetData(key);
        }
        else
        {
            std::cout << "Get from cache\n";
        }

        return cache_.at(key);
    }
private:
    std::map<std::string, std::string> cache_;
    VeryHeavyDataBase* real_db_;
};

class OneShotDB : public VeryHeavyDataBase
{
public:
    explicit OneShotDB(VeryHeavyDataBase* real_object, size_t shots = 1) : real_db_(real_object)
    {
        shotsNumber = shots;
    }
    std::string GetData(const std::string& key) noexcept
    {
        if (shotsNumber)
        {
            shotsNumber--;
            return real_db_->GetData(key);
        }
        else
            return "error";
    }
private:
    VeryHeavyDataBase* real_db_;
    static size_t shotsNumber;
};
size_t OneShotDB::shotsNumber = 1;

int main()
{
    //auto real_db = VeryHeavyDataBase();
    //auto cached_db = CacheProxyDB(std::addressof(real_db));
    //auto test_db = TestDB(std::addressof(real_db));
    //
    //std::cout << cached_db.GetData("key") << std::endl;
    //std::cout << cached_db.GetData("key") << std::endl;
    //std::cout << test_db.GetData("key") << std::endl;

    auto real_db = VeryHeavyDataBase();
    auto limit_db = OneShotDB(std::addressof(real_db), 2);

    std::cout << limit_db.GetData("key") << std::endl;
    std::cout << limit_db.GetData("key") << std::endl;
    std::cout << limit_db.GetData("key") << std::endl;

    return EXIT_SUCCESS;
}
