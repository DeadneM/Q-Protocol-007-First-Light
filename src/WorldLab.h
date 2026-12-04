#pragma once
#include <mutex>
#include <optional>
#include <string>
#include <cstdint>
namespace qp::worldlab {
struct Request { bool drop=false; int method=0; float distance=1.2f,lift=0.25f; std::uint64_t displayRid=0,at=0; };
inline std::mutex mutex;
inline bool armed=false;
inline int groundMethod=0,dropMethod=0;
inline float distance=1.2f,lift=0.25f;
inline std::uint64_t displayRid=0;
inline std::optional<Request> request;
inline std::string status="Not armed. Native methods are experimental; no gameplay result is assumed.";
inline void Message(const char* text){std::lock_guard<std::mutex> lock(mutex);status=text;}
inline void Queue(bool drop,std::uint64_t now){
    std::lock_guard<std::mutex> lock(mutex);
    if(!armed){status="Arm native experiments first.";return;}
    if(request){status="A request is already waiting; no duplicate queued.";return;}
    request=Request{drop,drop?dropMethod:groundMethod,distance,lift,displayRid,now};
    status="Request queued once. No automatic retry.";
}
inline std::optional<Request> Take(){std::lock_guard<std::mutex> lock(mutex);auto out=request;request.reset();return out;}
}
