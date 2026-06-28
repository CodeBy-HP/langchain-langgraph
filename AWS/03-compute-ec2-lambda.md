# 03 - Compute: EC2 and Lambda

## EC2

EC2 provides virtual machines called instances. You choose AMI, instance type, storage, network, security group, IAM role, and purchase model.

## EC2 Core Concepts

- AMI: machine image used to launch an instance.
- Instance type: CPU, memory, network, and hardware family.
- EBS: persistent block storage attached to an instance.
- Instance store: temporary physically attached storage; data is lost when instance stops/terminates.
- Security group: stateful virtual firewall for instances.
- Key pair or SSM Session Manager: secure access method.
- User data: bootstrap script that runs during first launch.

## EC2 Pricing Models

- On-Demand: pay per use, flexible.
- Reserved Instances/Savings Plans: cheaper for steady usage.
- Spot Instances: unused capacity, cheap, can be interrupted.
- Dedicated Hosts/Instances: physical isolation or licensing needs.

## Auto Scaling

Auto Scaling Group maintains desired instance count. It can scale based on CPU, request count, queue length, or custom CloudWatch metrics.

Good interview sentence: "I would place EC2 instances in private subnets across multiple AZs, attach them to an Auto Scaling Group, expose them through an ALB, and monitor with CloudWatch."

## Lambda

Lambda runs code without managing servers. You upload code, configure runtime, memory, timeout, environment variables, IAM role, and triggers.

## Lambda Concepts

- Handler: function entry point.
- Event source: service that invokes Lambda, such as API Gateway, S3, SQS, EventBridge, DynamoDB Streams.
- Execution role: IAM role used by the function.
- Cold start: extra latency when Lambda creates a new execution environment.
- Concurrency: number of function instances running at the same time.
- Timeout: maximum execution time per invocation.
- Layers: shared dependencies.
- DLQ/on-failure destination: captures failed async invocations.

## Lambda Invocation Types

- Synchronous: caller waits for response, for example API Gateway.
- Asynchronous: event is queued internally, for example S3 event.
- Poll-based: Lambda polls source, for example SQS or DynamoDB Streams.

## EC2 vs Lambda

Use EC2 when you need full OS control, long-running processes, custom networking, special agents, or predictable always-on workloads.

Use Lambda for event-driven tasks, APIs with variable traffic, automation, image processing, queue consumers, scheduled jobs, and glue code.

## Cross Questions

Q: Why is my Lambda slow on first request?
A: Cold start. Reduce package size, use faster runtime, keep dependencies small, increase memory if CPU-bound, use provisioned concurrency for strict latency.

Q: EC2 instance cannot access internet from private subnet. Why?
A: Private subnet needs route to NAT gateway in a public subnet. Security group/NACL must also allow traffic.

Q: How does Lambda access a private database?
A: Attach Lambda to VPC subnets and security groups that can reach the database. Ensure NAT path exists if Lambda also needs public internet.

Official references:

- https://docs.aws.amazon.com/AWSEC2/latest/UserGuide/concepts.html
- https://docs.aws.amazon.com/autoscaling/ec2/userguide/what-is-amazon-ec2-auto-scaling.html
- https://docs.aws.amazon.com/lambda/latest/dg/welcome.html
