## Classes

### Game

Obsahuje všetky informácie o hre

#### Fields
    - bots[]
    - bullets[]
    - Map
    - pings?

#### Methods
    - init() 
    - run()
    - tick()
    - gameEnd() - spočíta skóre a skončí

### Bot

Obsahuje informácie o jednom vojakovi

#### Fields
    - name
    - team name
    - id?
    - position
    - size
    - hp
    - Gun 
        - range, damage, ammo

#### Methods
    - move()
    - shoot() - create bullet/s?
    - calculate fov()
    - take damage()


### Map

Informácie o teréne

#### Fields
    - width
    - height
    - tiles[][]
    - scoring zone[][]

#### Methods
    - is transparent()
    - is inside()
    - is solid()
    - is blocking()
    - is player()
    - get player()

### Bullet


#### Fields
    - start pos, end pos ?
    - float x, y
    - damage
    - speed
    - range

#### Methods
    - tick()
