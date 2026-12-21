// One inference path for every quantized feed-forward policy.
// Keep biases, scales, accumulation order and every intermediate ReLU unchanged.
template<int... Dims>struct Network;
template<int A,int B>struct Network<A,B>{
    Tensor<A,B> last;
    explicit Network(const char32_t*blob):last(blob){}
    template<bool R=false>void infer(const float*x,float*y)const{last.template run<R>(x,y);}
};
template<int A,int B,int C,int...Tail>struct Network<A,B,C,Tail...>{
    Tensor<A,B> first;
    Network<B,C,Tail...> rest;
    template<class...Args>Network(const char32_t*blob,Args...args):first(blob),rest(args...){}
    template<bool R=false>void infer(const float*x,float*y)const{
        alignas(32)float buffer[B];
        first.template run<R>(x,buffer);
        rest.template infer<true>(buffer,y);
    }
};
template<const auto&net>void dispatch(const float*x,float*y){net.infer(x,y);}
