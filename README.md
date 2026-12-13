# HndRelay

The point of this is to find an existing handle to a specific process and then abuse it to your advantage by duplicating it into your own process, with that you can then use simple user mode IO like in this repository -> [MemIO](https://github.com/0x340/MemIO)

The reason you would do this is because with that you never make a direct request on the target itself, so you avoid OpenProcess and the chain between your process and the target is longer

Also the handle that is copied currently has those flags ->
```
PROCESS_QUERY_INFORMATION | PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION
```
you can ofc change them but if it doesn't find a handle with the flags it will just return a nullptr

> *Also because of modern ACs mostly being kernel nowadays it's not really usable against any of them since even duplications of handles can be seen with for example `ObRegisterCallbacks`*

**Requirements**

- Windows 10 x64
- MSVC
- C++20
- Administrator

### Example

```cpp
#include "handle.hpp"

i32 main( )
{
    HANDLE target_handle = handle::get_handle( 1234 ); // you have to put the right PID

    if ( !target_handle )
    {
        return { 1 }; // if nothing was found
    }

    NtClose( target_handle );

    return { 0 };
}
```
<div align="center">
  I would appreciate  a star
</div>
