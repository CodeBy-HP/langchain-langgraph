# 04 - Storage: S3, EBS, EFS

## S3

S3 is object storage. It stores data as objects inside buckets. Each object has a key, metadata, data, and optional version ID.

## S3 Concepts

- Bucket: container for objects. Bucket names are globally unique.
- Object key: full path-like name of an object.
- Versioning: keeps multiple versions of objects.
- Lifecycle rules: transition or expire objects automatically.
- Storage class: cost and access pattern option.
- Bucket policy: resource-based policy for bucket access.
- Block Public Access: guardrail to prevent public exposure.
- Pre-signed URL: temporary URL to upload or download an object.

## S3 Storage Classes

- Standard: frequent access.
- Intelligent-Tiering: automatic movement based on access pattern.
- Standard-IA: infrequent access, quick retrieval.
- One Zone-IA: lower cost, one AZ.
- Glacier Instant Retrieval/Flexible Retrieval/Deep Archive: archival storage.

## S3 Security

- IAM policies control identity access.
- Bucket policies control resource access.
- ACLs are legacy; prefer policies.
- Enable encryption at rest with SSE-S3, SSE-KMS, or SSE-C.
- Use HTTPS for encryption in transit.
- Use versioning and MFA Delete for critical buckets.
- Use access logs, CloudTrail data events, and S3 Inventory when needed.

## S3 Consistency

S3 provides strong read-after-write consistency for PUT, DELETE, and LIST operations. In interview terms: after writing an object successfully, later reads and lists reflect it.

## EBS

EBS is block storage for EC2. It behaves like a disk attached to one instance in an AZ.

- Good for OS disks and databases on EC2.
- Supports snapshots to S3-managed storage.
- Volumes are AZ-scoped.

## EFS

EFS is elastic shared file storage using NFS. Multiple EC2 instances, containers, or Lambda functions can access it.

## S3 vs EBS vs EFS

- S3: object storage, highly durable, web-scale, not mounted as a normal disk by default.
- EBS: block storage, attached to EC2, low-latency disk.
- EFS: shared file system across multiple compute resources.

## Cross Questions

Q: Static website hosting?
A: S3 can host static files. For production, use CloudFront, ACM certificate, Route 53, and origin access control.

Q: User cannot access S3 object though bucket policy allows it. Why?
A: Check IAM explicit deny, Block Public Access, KMS key permissions, object ownership, wrong ARN, condition mismatch, VPC endpoint policy.

Q: How to reduce S3 cost?
A: Lifecycle rules, Intelligent-Tiering, delete incomplete multipart uploads, compress data, choose right storage class, avoid unnecessary requests and data transfer.

Official references:

- https://docs.aws.amazon.com/AmazonS3/latest/userguide/Welcome.html
- https://docs.aws.amazon.com/AmazonS3/latest/userguide/UsingBucket.html
- https://docs.aws.amazon.com/ebs/latest/userguide/what-is-ebs.html
- https://docs.aws.amazon.com/efs/latest/ug/whatisefs.html
