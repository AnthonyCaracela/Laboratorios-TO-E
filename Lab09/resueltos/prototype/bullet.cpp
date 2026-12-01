#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>

using namespace std;

class Bullet {
protected:
    string _bulletName;
    float _speed;
    float _firePower;
    float _damagePower;
    float _direction = 0;

public:
    Bullet(string bulletName, float speed, float firePower, float damagePower)
        : _bulletName(move(bulletName)), _speed(speed), _firePower(firePower),
          _damagePower(damagePower) {}
    virtual ~Bullet() = default;
    virtual unique_ptr<Bullet> clone() const = 0;

    void fire(float direction) {
        _direction = direction;
        cout << "Name        : " << _bulletName << '\n'
             << "Speed       : " << _speed << '\n'
             << "FirePower   : " << _firePower << '\n'
             << "DamagePower : " << _damagePower << '\n'
             << "Direction   : " << _direction << "\n\n";
    }
};

class SimpleBullet : public Bullet {
public:
    using Bullet::Bullet;
    unique_ptr<Bullet> clone() const override { return make_unique<SimpleBullet>(*this); }
};

class GoodBullet : public Bullet {
public:
    using Bullet::Bullet;
    unique_ptr<Bullet> clone() const override { return make_unique<GoodBullet>(*this); }
};

enum BulletType { SIMPLE, GOOD };

class BulletFactory {
    unordered_map<BulletType, unique_ptr<Bullet>> m_Bullets;

public:
    BulletFactory() {
        m_Bullets[SIMPLE] = make_unique<SimpleBullet>("Simple Bullet", 50, 75, 75);
        m_Bullets[GOOD] = make_unique<GoodBullet>("Good Bullet", 75, 100, 100);
    }

    unique_ptr<Bullet> createBullet(BulletType type) const {
        return m_Bullets.at(type)->clone();
    }
};

int main() {
    BulletFactory bulletFactory;
    auto bullet = bulletFactory.createBullet(SIMPLE);
    bullet->fire(90);
    bullet = bulletFactory.createBullet(GOOD);
    bullet->fire(100);
}
