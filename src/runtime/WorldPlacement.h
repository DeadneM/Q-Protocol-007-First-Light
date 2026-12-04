#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <cstddef>
namespace qp::worldlab {
struct WorldPacket { std::uint32_t item=0,padding[3]{}; float rotation[4]{0,0,0,1}; float position[4]{}; };
struct DropPacket { std::uint32_t state=0,humanoid=0,mode=0,item=0,stamp=0; };
static_assert(sizeof(WorldPacket)==48 && offsetof(WorldPacket,rotation)==16 && offsetof(WorldPacket,position)==32);
static_assert(sizeof(DropPacket)==20);
inline bool BuildPlacement(const std::array<float,12>& matrix,float distance,float lift,WorldPacket& out){
    for(float f:matrix)if(!std::isfinite(f)||std::abs(f)>1000000.f)return false;
    if(!std::isfinite(distance)||!std::isfinite(lift)||distance<0.5f||distance>3.f||lift<0.1f||lift>0.8f)return false;
    for(unsigned row=0;row<3;++row){float n=0;for(unsigned c=0;c<3;++c)n+=matrix[row*3+c]*matrix[row*3+c];if(std::abs(n-1.f)>0.05f)return false;}
    for(unsigned a=0;a<3;++a)for(unsigned b=a+1;b<3;++b){float dot=0;for(unsigned c=0;c<3;++c)dot+=matrix[a*3+c]*matrix[b*3+c];if(std::abs(dot)>0.05f)return false;}
    const float x=matrix[3],y=matrix[4],n=std::sqrt(x*x+y*y);
    if(n<0.5f)return false;
    out.position[0]=matrix[9]+distance*x/n;out.position[1]=matrix[10]+distance*y/n;out.position[2]=matrix[11]+lift;out.position[3]=0;
    return true; // Candidate local +Y / world +Z mapping; no floor raycast is claimed.
}
}
