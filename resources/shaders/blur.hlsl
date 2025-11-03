// Gaussian Blur Shader for HyperDock
// Used for creating blur effects on dock background and icons

cbuffer BlurParams : register(b0)
{
    float2 direction;    // Blur direction (horizontal or vertical)
    float radius;        // Blur radius
    float strength;      // Blur strength
};

Texture2D inputTexture : register(t0);
SamplerState linearSampler : register(s0);

struct VS_INPUT
{
    float4 pos : POSITION;
    float2 uv : TEXCOORD0;
};

struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD0;
};

// Vertex Shader
PS_INPUT VS(VS_INPUT input)
{
    PS_INPUT output;
    output.pos = input.pos;
    output.uv = input.uv;
    return output;
}

// Gaussian weight calculation
float Gaussian(float x, float sigma)
{
    float twoSigmaSq = 2.0 * sigma * sigma;
    return exp(-(x * x) / twoSigmaSq) / sqrt(3.14159265 * twoSigmaSq);
}

// Pixel Shader - Gaussian Blur
float4 PS(PS_INPUT input) : SV_Target
{
    float4 color = float4(0.0, 0.0, 0.0, 0.0);
    float totalWeight = 0.0;

    float sigma = radius / 3.0;

    // Sample along blur direction
    for (float i = -radius; i <= radius; i += 1.0)
    {
        float2 offset = direction * i;
        float weight = Gaussian(i, sigma);

        color += inputTexture.Sample(linearSampler, input.uv + offset) * weight;
        totalWeight += weight;
    }

    // Normalize
    color /= totalWeight;
    color.a *= strength;

    return color;
}
