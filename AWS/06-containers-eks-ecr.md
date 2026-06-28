# 06 - Containers: ECR and EKS

## Containers on AWS

Container flow:

1. Build Docker image.
2. Push image to ECR.
3. Run image on ECS, EKS, Lambda container image, or EC2.
4. Expose service using load balancer or API Gateway.
5. Monitor logs and metrics using CloudWatch/Prometheus/OpenTelemetry.

## ECR

Amazon ECR is a managed container image registry.

Key features:

- Private repositories for Docker/OCI images.
- Public repositories through ECR Public.
- IAM-based image push/pull permissions.
- Image scanning.
- Lifecycle policies to expire old images.
- Encryption at rest.

Common commands:

```bash
aws ecr get-login-password --region ap-south-1 | docker login --username AWS --password-stdin <account-id>.dkr.ecr.ap-south-1.amazonaws.com
docker build -t my-app .
docker tag my-app:latest <account-id>.dkr.ecr.ap-south-1.amazonaws.com/my-app:latest
docker push <account-id>.dkr.ecr.ap-south-1.amazonaws.com/my-app:latest
```

## EKS

Amazon EKS is managed Kubernetes. AWS manages the Kubernetes control plane. You manage worker nodes, workloads, networking, IAM integration, scaling, and observability.

## EKS Core Concepts

- Cluster: Kubernetes control plane plus worker compute.
- Node group: EC2 worker nodes managed by EKS.
- Fargate profile: run pods without managing EC2 nodes.
- Pod: smallest deployable unit.
- Deployment: manages replica pods and rolling updates.
- Service: stable network endpoint for pods.
- Ingress: HTTP routing, often backed by ALB through AWS Load Balancer Controller.
- ConfigMap/Secret: configuration and sensitive values.
- Namespace: logical isolation inside cluster.

## EKS Networking

EKS usually uses Amazon VPC CNI, where pods receive VPC IP addresses. This helps pods communicate with AWS resources using normal VPC networking.

Security usually combines:

- Kubernetes RBAC.
- IAM permissions.
- Security groups.
- Network policies if configured.
- Private endpoint/access restrictions for cluster API.

## IAM Roles for Service Accounts

IRSA lets a Kubernetes service account assume an IAM role. This is preferred over giving broad permissions to nodes.

Example: only a specific pod that reads S3 gets `s3:GetObject`, not every pod on the node.

## EKS vs ECS

EKS:

- Best if company uses Kubernetes.
- More portable across environments.
- More operational complexity.

ECS:

- AWS-native container orchestration.
- Simpler than Kubernetes.
- Deep AWS integration.

## Cross Questions

Q: ImagePullBackOff in EKS?
A: Check image name/tag, ECR login permission, repository policy, node IAM role or IRSA, network route to ECR, and image existence.

Q: Pod is running but service not reachable?
A: Check service selector labels, target port, pod readiness, security groups, ingress/load balancer configuration, and route tables.

Q: How do you deploy a new version safely?
A: Use Kubernetes Deployment rolling update, readiness probes, health checks, rollback, and monitor errors/latency.

Official references:

- https://docs.aws.amazon.com/AmazonECR/latest/userguide/what-is-ecr.html
- https://docs.aws.amazon.com/eks/latest/userguide/what-is-eks.html
- https://docs.aws.amazon.com/eks/latest/userguide/iam-roles-for-service-accounts.html
