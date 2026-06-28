# 05 - Networking, Load Balancers, API Gateway

## VPC

A VPC is a logically isolated network in AWS. You define IP range, subnets, route tables, gateways, security rules, and connectivity.

## VPC Components

- CIDR block: IP range for the VPC, for example `10.0.0.0/16`.
- Subnet: segment of VPC inside one AZ.
- Public subnet: route table has route to internet gateway.
- Private subnet: no direct route to internet gateway.
- Internet Gateway: enables internet access for public subnet resources.
- NAT Gateway: lets private subnet resources reach internet without accepting inbound internet connections.
- Route table: decides where traffic goes.
- Security group: stateful firewall attached to ENI/resources.
- NACL: stateless subnet-level firewall.
- VPC endpoint: private access to AWS services without public internet.

## Security Group vs NACL

Security group:

- Stateful.
- Attached to resource/network interface.
- Supports allow rules only.
- Return traffic is automatically allowed.

NACL:

- Stateless.
- Attached to subnet.
- Supports allow and deny rules.
- Inbound and outbound rules must both be configured.

## Load Balancers

Elastic Load Balancing distributes traffic to healthy targets.

## ALB vs NLB vs Gateway Load Balancer

- ALB: Layer 7 HTTP/HTTPS, path-based and host-based routing, good for web apps and microservices.
- NLB: Layer 4 TCP/UDP/TLS, very high performance, static IP support, good for low-latency network traffic.
- Gateway Load Balancer: deploy and scale third-party virtual appliances such as firewalls.

## Health Checks

Load balancers use health checks to route traffic only to healthy targets. If an EC2 instance or container fails health checks, traffic is stopped until it recovers.

## API Gateway

API Gateway creates and manages APIs. It can route requests to Lambda, HTTP services, AWS services, or VPC links.

## API Gateway Features

- REST APIs, HTTP APIs, WebSocket APIs.
- Authentication using IAM, Cognito, Lambda authorizers, JWT authorizers.
- Throttling and rate limiting.
- Request/response transformation.
- Stages and deployments.
- Caching for REST APIs.
- Custom domains.

## API Gateway vs ALB

Use API Gateway for managed API features: auth, throttling, API keys, usage plans, validation, stages, and serverless integration.

Use ALB when routing HTTP traffic to EC2/ECS/EKS services, especially inside a VPC, and when you need simpler load balancing at lower cost for high-volume traffic.

## Cross Questions

Q: Public subnet vs private subnet?
A: Public subnet has route to internet gateway. Private subnet does not have direct internet inbound path.

Q: Why put EC2 in private subnet behind ALB?
A: Users reach only the ALB. Backend instances are not directly exposed to internet.

Q: API Gateway returns 502 with Lambda. Why?
A: Lambda error, wrong integration response format, timeout, permission issue, or malformed proxy response.

Official references:

- https://docs.aws.amazon.com/vpc/latest/userguide/what-is-amazon-vpc.html
- https://docs.aws.amazon.com/elasticloadbalancing/latest/userguide/what-is-load-balancing.html
- https://docs.aws.amazon.com/apigateway/latest/developerguide/welcome.html
