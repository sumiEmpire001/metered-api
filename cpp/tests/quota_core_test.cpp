#include "metered/quota_core.hpp"
#include <cassert>
int main(){metered::QuotaCore q(10,100,0xfffffff0u);assert(q.valid());assert(q.charge(1,6,0xfffffff1u));assert(q.charge(1,6,0xfffffff2u));assert(!q.charge(1,5,0xfffffff2u));assert(q.used()==6);assert(!q.charge(2,5,0xfffffff3u));assert(q.charge(2,4,0xfffffff4u));assert(q.remaining()==0);assert(q.charge(3,2,0x54u));assert(q.used()==2);}
