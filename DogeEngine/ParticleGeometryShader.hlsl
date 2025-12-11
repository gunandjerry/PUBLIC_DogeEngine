struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float size : TEXCOORD0;
    float2 uv : TEXCOORD1;
};

[maxvertexcount(4)]
void main(point PS_INPUT input[1], inout TriangleStream<PS_INPUT> stream)
{
    float4 center = input[0].pos;
    float size = input[0].size;
	
    float2 offset[4] =
    {
        float2(-size, size),
		float2(size, size),
		float2(size, -size),
		float2(-size, -size)
    };
	
    float2 uv[4] =
    {
        float2(0, 0),
		float2(1, 0),
		float2(1, 1),
		float2(0, 1)
    };
	
    [unroll]
    for (int i = 0; i < 4; ++i)
    {
        PS_INPUT output;
        output.pos = center;
        output.pos.xy += offset[i];
        output.size = size;
        output.uv = uv[i];
        
        stream.Append(output);
    }
    
    stream.RestartStrip();
}