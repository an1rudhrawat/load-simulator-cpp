class Socket {
    private:
        int fd_ = -1;

    public:
    ~Socket();

    Socket() = default;

    Socket(const Socket&) = delete; // prevents copying like Socket b(a)
    Socket &operator = (const Socket&) = delete; // prevents copying like b = a

    bool create(int domain, int type, int protocol);

    int fd() const; // getter for fd, ensure func does not change value
};