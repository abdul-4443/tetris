#include"blocks.h"

class L_block : public parentBlockClass{
public:
    L_block(){
        id = 1;
        cells[0] = {position(0, 2), position(1, 0), position(1, 1), position(1, 2)};        
        cells[1] = {position(0, 1), position(1, 1), position(2, 1), position(2, 2)};        
        cells[2] = {position(1, 0), position(1, 1), position(1, 2), position(2, 0)};        
        cells[3] = {position(0, 0), position(0, 1), position(1, 1), position(2, 1)};        
        movement(0, 3);
    }
};
class J_block : public parentBlockClass{
public:
    J_block(){
        id = 2;
        cells[0] = {position(0, 0), position(1, 0), position(1, 1), position(1, 2)};        
        cells[1] = {position(0, 1), position(0, 2), position(1, 1), position(2, 1)};        
        cells[2] = {position(1, 0), position(1, 1), position(1, 2), position(2, 2)};        
        cells[3] = {position(0, 1), position(1, 1), position(2, 0), position(2, 1)};        
        movement(0, 3);
    }
};
class I_block : public parentBlockClass{
public:
    I_block(){
        id = 3;
        cells[0] = {position(1, 0), position(1, 1), position(1, 2), position(1, 3)};        
        cells[1] = {position(0, 2), position(1, 2), position(2, 2), position(3, 2)};        
        cells[2] = {position(2, 0), position(2, 1), position(2, 2), position(2, 3)};        
        cells[3] = {position(0, 1), position(1, 1), position(2, 1), position(3, 1)};        
        movement(0, 3);
    }
};

class O_block : public parentBlockClass{
public:
    O_block(){
        id = 4;
        cells[0] = {position(0, 0), position(0, 1), position(1, 0), position(1, 1)};
        movement(0, 4);
    }
};
class S_block : public parentBlockClass{
public:
    S_block(){
        id = 5;
        cells[0] = {position(0, 1), position(0, 2), position(1, 0), position(1, 1)};        
        cells[1] = {position(0, 1), position(1, 1), position(1, 2), position(2, 2)};        
        cells[2] = {position(1, 1), position(1, 2), position(2, 0), position(2, 1)};        
        cells[3] = {position(0, 0), position(1, 0), position(1, 1), position(2, 1)};        
        movement(0, 3);
    }
};
class T_block : public parentBlockClass{
public:
    T_block(){
        id = 6;
        cells[0] = {position(0, 1), position(1, 0), position(1, 1), position(1, 2)};        
        cells[1] = {position(0, 1), position(1, 1), position(1, 2), position(2, 1)};        
        cells[2] = {position(1, 0), position(1, 1), position(1, 2), position(2, 1)};        
        cells[3] = {position(0, 1), position(1, 0), position(1, 1), position(2, 1)};        
        movement(-1, 3);
    }
};
class Z_block : public parentBlockClass{
public:
    Z_block(){
        id = 7;
        cells[0] = {position(0, 0), position(0, 1), position(1, 1), position(1, 2)};        
        cells[1] = {position(0, 2), position(1, 1), position(1, 2), position(2, 1)};        
        cells[2] = {position(1, 0), position(1, 1), position(2, 1), position(2, 2)};        
        cells[3] = {position(0, 1), position(1, 0), position(1, 1), position(2, 0)};        
        movement(0, 3);
    }
};