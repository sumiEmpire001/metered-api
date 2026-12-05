#pragma once
#include <cstddef>
#include <cstdint>
namespace metered {
struct Receipt {uint32_t id;uint32_t units;};
class QuotaCore {
 uint32_t quota_,used_,window_,start_; Receipt receipts_[32];size_t count_;
public:
 QuotaCore(uint32_t quota,uint32_t window,uint32_t start):quota_(quota),used_(0),window_(window),start_(start),count_(0){}
 bool valid()const{return quota_>0&&window_>0&&window_<0x80000000u;}
 bool charge(uint32_t id,uint32_t units,uint32_t now){
  if(!valid()||!id||!units)return false;
  for(size_t i=0;i<count_;++i)if(receipts_[i].id==id)return receipts_[i].units==units;
  uint32_t age=uint32_t(now-start_);if(age>=0x80000000u)return false;
  if(age>=window_){uint32_t steps=age/window_;start_+=steps*window_;used_=0;}
  if(units>quota_-used_||count_>=32)return false;
  used_+=units;receipts_[count_++]=Receipt{id,units};return true;
 }
 uint32_t used()const{return used_;}
 uint32_t remaining()const{return used_>=quota_?0:quota_-used_;}
};
}