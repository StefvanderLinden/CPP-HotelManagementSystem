#include <vector>
#include <string>

class ILogRepository {
public:
    virtual ~ILogRepository() = default;
    virtual void add(const std::string& message) = 0;
    virtual std::vector<std::string> findAll() = 0;
};